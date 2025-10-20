#include <iostream>
#include <algorithm>
#include <string>   // for to_string
#include "ATM.hpp"

// 运行 ATM 主循环：负责登录与会话切换
void ATM::run() {
	ui.appInit();  // 初始化界面  
	while (true) {
		ui.inputAccount();  // 提示输入账号  
		command = ui.getCommand();  // 读取用户输入（不去首尾空白）  
		if (command == "0") { server.exitATM(); ui.exitATM(); exit(0); }  // 快速退出  
		// 使用 Server 提供的账号格式校验（规范后必须为19位数字）
		if (!server.isAccountFormatValidInput(command)) {
			ui.info("Invalid account format, please try again.");  // 格式提示（英文）
			continue;
		}
		server.setAccount(command); // 设置账号（内部会规范化为纯数字）  
		if (server.readCommand(command)) { // 简单数字检查
			if (server.checkAccount()) { // 加载并校验账号（会从数据文件加载用户数据）
				while (true) {
					ui.inputPassword();  // 提示输入密码  
					command = ui.getCommand();  // 读取密码  
					server.setPassword(command); // 设置当前输入密码  
					if (server.readCommand(command)) { // 校验命令格式（数字）
						if (server.checkPassword()) { // 校验密码正确性
							mainMenu();  // 进入主菜单  
							break;
						} else if (command == "0") {
							exitATM();  // 退出
						} else {
							int timesLeft = server.getPasswordTimesLeft(); // 取剩余尝试次数
							ui.errorPassword(timesLeft);  // 提示错误次数  
							if (timesLeft == 0) {
								exitATM();  // 超过次数退出  
							}
						}
					} else {
						ui.inputError();  // 输入错误提示  
					}
				}
			} else if (command == "0") {
				exitATM();  // 退出
			} else {
				ui.errorAccount();  // 账号不存在或格式问题提示  
			}
		} else {
			ui.inputError();  // 输入错误提示  
		}
	}
}

// 显示主菜单并处理选择（加入异常保护，避免崩溃）
void ATM::mainMenu() {
    while (true) {
        try {
            // 欢迎语，显示当前用户名
            std::string name = server.getCurrentUserName();            // 取用户名  
            if (!name.empty()) ui.info("Welcome " + name + "!");      // 欢迎显示  
            ui.printMainMenu();  // 打印主菜单界面  
            command = ui.getCommand();  // 读取用户命令（同一行输入）  
            if (command == "0") {
                ui.info("Logged out. Returning to account input.");
                return;  // 返回登录循环  
            }
            if (server.readCommand(command)) { // 简单检查
                int choice = server.checkMainMenuCommand(command); // 解析命令（不再内部 getline）
                switch (choice) {
                    case 1: balance(); break;      // 查询余额  
                    case 2: withdraw(); break;     // 取款  
                    case 3: transfer(); break;     // 转账  
                    case 4: changePassword(); break; // 修改密码  
                    case 5: exitATM(); break;      // 退出程序  
                    default: ui.commandError(); break;  // 无效命令提示  
                }
            } else {
                ui.inputError();  // 输入错误提示  
            }
        } catch (const std::exception &e) {
            ui.info(std::string("Error: ") + e.what());  // 捕获标准异常，提示并返回主菜单  
            return;
        } catch (...) {
            ui.info("Unknown error occurred.");  // 其它异常保护  
            return;
        }
    }
}

// 查询余额：显示当前用户余额，并同时显示当日剩余可取金额
void ATM::balance() {
    ui.showBalance(server.getBalance());  // 调用 UI 显示余额  
    // 同步显示当日剩余取款上限（英文）
    ui.info(std::string("Daily remaining withdraw limit: ") + std::to_string(server.getDailyWithdrawAmountLeft()));
}

// 取款流程：包含各种校验并给出用户提示
void ATM::withdraw() {
    while (true) {
        // 在取款界面简短显示单次上限与当日剩余（英文）
        ui.info(std::string("Single limit: ") + std::to_string(server.getSingleTimeLimited())
                + "  Daily remaining: " + std::to_string(server.getDailyWithdrawAmountLeft()));
        ui.withdrawCash();  // 提示输入取款金额  
        command = ui.getCommand();  // 读取输入  
        server.setWithdrawAmount(command);  // 设置取款金额  
        if (server.readCommand(command)) {
            if (command == "0") {
                break;  // 取消取款返回  
            }
            int status = server.checkWithdrawAmount();  // 校验并尝试取款  
            if (status == 1) {
                ui.withdrawSucceeded();  // 取款成功提示  
                break;
            } else if (status == 2) {
                ui.insufficientBalance();  // 余额不足提示  
                // 自动返回主菜单（不在本函数内继续循环）
                return;
            } else if (status == 3) {
                ui.amountNotSupported();  // 金额不支持提示  
            } else if (status == 4) {
                long long remain = server.getDailyWithdrawAmountLeft();
                ui.amountDailyLimited(remain);  // 超过当日限额提示  
                // 自动返回主菜单
                return;
            } else if (status == 5) {
                long long singleLimit = server.getSingleTimeLimited();
                ui.singleTimeAmountLimited(singleLimit);  // 超过单次限额提示  
            } else {
                ui.inputError();  // 其它输入错误提示  
            }
        } else {
            ui.inputError();  // 非数字输入提示  
        }
    }
}

// 转账流程：包括目标账号校验与金额校验
void ATM::transfer() {
    while (true) {
        ui.transferInit();  // 提示输入目标账号  
        command = ui.getCommand();  // 读取目标账号  
        if (command == "0") {
            break;  // 取消转账返回  
        }
        server.setDestAccount1(command);  // 保存第一次输入的目标账号  
        if (!server.readCommand(command)) { // 输入格式非法 -> 返回主菜单
            ui.inputError();  // 输入格式错误提示  
            return;           // 转账失败，返回主菜单
        }
        if (!server.checkTransferAccount()) { // 目标账号不存在 -> 返回主菜单
            ui.transferAccountError();  // 目标账号不存在提示  
            return;                     // 转账失败，返回主菜单
        }

        ui.transferConfirm();  // 提示再次输入目标账号以确认  
        command = ui.getCommand();  // 读取确认账号  
        server.setDestAccount2(command);  // 保存确认账号  
        if (!server.readCommand(command)) { // 确认输入非法 -> 返回主菜单
            ui.inputError();  // 输入格式错误提示  
            return;           // 转账失败，返回主菜单
        }
        if (!server.confirmSecondAccount()) { // 两次账号不一致 -> 返回主菜单
            ui.transferAccountError();  // 两次账号不一致提示  
            return;                     // 转账失败，返回主菜单
        }

        ui.transferAmount();  // 提示输入转账金额  
        command = ui.getCommand();  // 读取金额  
        server.setTransferAmount(command);  // 设置转账金额  
        if (!server.readCommand(command)) { // 金额输入非法 -> 返回主菜单
            ui.inputError();  // 输入格式错误提示  
            return;           // 转账失败，返回主菜单
        }
        if (!server.checkTransferAmount()) { // 转账执行失败（金额无效或余额不足） -> 返回主菜单
            ui.transferAmountError();  // 转账金额错误或余额不足提示  
            return;                    // 转账失败，返回主菜单
        }

        // 转账成功
        ui.transferSucceeded();  // 转账成功提示  
        break;
    }
}

// 修改密码流程：校验密码格式并确认
void ATM::changePassword() {
    while (true) {
        ui.changePSWInit();  // 提示输入新密码  
        command = ui.getCommand();  // 读取密码  
        if (command == "0") {
            break;  // 取消修改返回  
        }
        server.setNewPassword1(command);  // 保存第一次输入的新密码  
        if (server.readCommand(command)) {
            if (server.checkNewPassword()) {
                ui.PSWConfirm();  // 提示再次输入以确认  
                command = ui.getCommand();  // 读取确认密码  
                server.setNewPassword2(command);  // 保存确认密码  
                if (server.readCommand(command)) {
                    if (server.checkSecondNewPassword()) {
                        ui.pswChangeSucceeded();  // 密码修改成功提示  
                        break;
                    } else {
                        ui.passwordSecondError();  // 两次密码不一致提示  
                    }
                } else {
                    ui.inputError();  // 输入格式错误提示  
                }
            } else {
                ui.passwordLengthLimited();  // 密码长度或格式错误提示  
            }
        } else {
            ui.inputError();  // 输入格式错误提示  
        }
    }
}

// 退出 ATM：保存/清理并退出程序
void ATM::exitATM() {
    server.exitATM();  // 服务器端退出处理（占位）  
    ui.exitATM();  // UI 退出提示  
    exit(0);  // 退出进程  
}