#include <iostream>
#include <string>
#include "ATM.hpp"
#include "UI.hpp"
#include "Server.hpp"
using namespace std;

// 主循环（符合 test.pdf 第1点“程序启动流程”）
void ATM::run() {
    while (true) {
        ui.appInit();
        ui.printInitMenu();
        command = ui.getCommand();
        
        // 处理初始化菜单（登录/重置/退出）
        if (command == "1") {
            // 登录流程（符合 test.pdf 第3-4点“账号密码验证”）
            while (true) {
                ui.inputAccount();
                command = ui.getCommand();
                if (command == "0") break; // 返回初始化菜单
                
                // ATM 获取 Server 账号格式校验结果（无 UI 直接调用 Server）
                if (!server.isAccountFormatValidInput(command)) {
                    ui.info("Invalid account format, please try again.");
                    continue;
                }
                server.setAccount(command);
                
                // ATM 获取 Server 账号存在性结果
                if (server.readCommand(command) && server.checkAccount()) {
                    bool loginSuccess = false;
                    // 密码验证（符合 test.pdf 第4点“3次错误锁定”）
                    while (server.getPasswordTimesLeft() > 0) {
                        ui.inputPassword();
                        command = ui.getCommand();
                        if (command == "0") break;
                        
                        server.setPassword(command);
                        // ATM 获取 Server 密码验证结果
                        if (server.readCommand(command)) {
                            if (server.checkPassword()) {
                                loginSuccess = true;
                                break;
                            } else {
                                // ATM 获取 Server 剩余尝试次数，传递给 UI
                                int timesLeft = server.getPasswordTimesLeft();
                                ui.errorPassword(timesLeft);
                                if (timesLeft == 0) break;
                            }
                        } else {
                            ui.inputError();
                        }
                    }
                    if (loginSuccess) {
                        mainMenu(); // 进入主菜单
                        break;
                    } else if (server.getPasswordTimesLeft() == 0) {
                        ui.errorPassword(0);
                        exitATM(); // 锁卡后退出
                    }
                } else {
                    ui.errorAccount();
                }
            }
        } else if (command == "2") {
            // 重置流程（符合新增功能要求）
            ui.resetConfirm();
            command = ui.getCommand();
            if (command == "YES") {
                // ATM 获取 Server 重置结果，传递给 UI
                if (server.resetAllAccounts()) {
                    ui.resetSucceeded();
                } else {
                    ui.resetFailed();
                }
            } else {
                ui.info("Reset operation cancelled.");
                system("read -n 1 -s -p \"Press any key to continue...\"");
            }
        } else if (command == "3") {
            exitATM(); // 退出程序
        } else {
            ui.commandError();
        }
    }
}

// 主菜单（符合 test.pdf 第5点“主菜单功能选择”）
void ATM::mainMenu() {
    while (true) {
        try {
            // ATM 获取 Server 当前用户名，传递给 UI
            string userName = server.getCurrentUserName();
            if (!userName.empty()) {
                ui.info("Welcome " + userName + "!");
            }
            ui.printMainMenu();
            command = ui.getCommand();
            
            if (command == "0") {
                ui.info("Logged out. Returning to initial option.");
                return; // 返回初始化菜单
            }
            
            // ATM 获取 Server 命令校验结果
            if (server.readCommand(command)) {
                int choice = server.checkMainMenuCommand(command);
                switch (choice) {
                    case 1: balance(); break;    // 余额查询
                    case 2: withdraw(); break;   // 取款
                    case 3: transfer(); break;   // 转账
                    case 4: changePassword(); break; // 改密
                    case 5: exitATM(); break;    // 退出
                    default: ui.commandError(); break;
                }
            } else {
                ui.inputError();
            }
        } catch (...) {
            ui.info("Unknown error occurred.");
            return;
        }
    }
}

// 余额查询（ATM 传递 Server 数据给 UI，符合 readme.pdf 第4点）
void ATM::balance() {
    // ATM 从 Server 获取“余额”和“单日剩余额”
    long long balance = server.getBalance();
    long long dailyLeft = server.getDailyWithdrawAmountLeft();
    // 传递数据给 UI，无 UI 直接调用 Server
    ui.showBalance(balance, dailyLeft);
}

// 取款（ATM 传递 Server 数据给 UI，符合 readme.pdf 第5点）
void ATM::withdraw() {
    while (true) {
        // ATM 从 Server 获取“单笔限额”和“单日剩余额”
        long long singleLimit = server.getSingleTimeLimited();
        long long dailyLeft = server.getDailyWithdrawAmountLeft();
        // 传递数据给 UI
        ui.withdrawCash(singleLimit, dailyLeft);
        
        command = ui.getCommand();
        server.setWithdrawAmount(command);
        if (server.readCommand(command)) {
            if (command == "0") break;
            
            // ATM 获取 Server 取款校验结果
            int status = server.checkWithdrawAmount();
            if (status == 1) {
                // ATM 获取 Server 新余额，传递给 UI
                long long newBalance = server.getBalance();
                ui.withdrawSucceeded(newBalance);
                break;
            } else if (status == 2) {
                // ATM 获取 Server 当前余额，传递给 UI
                long long currentBalance = server.getBalance();
                ui.insufficientBalance(currentBalance);
                break;
            } else if (status == 3) {
                ui.amountNotSupported();
            } else if (status == 4) {
                // ATM 获取 Server 剩余额度，传递给 UI
                long long remain = server.getDailyWithdrawAmountLeft();
                ui.amountDailyLimited(remain);
                break;
            } else if (status == 5) {
                // ATM 获取 Server 单笔限额，传递给 UI
                long long limit = server.getSingleTimeLimited();
                ui.singleTimeAmountLimited(limit);
            } else {
                ui.inputError();
            }
        } else {
            ui.inputError();
        }
    }
}

// 转账（ATM 传递 Server 数据给 UI，符合 readme.pdf 第6点）
void ATM::transfer() {
    while (true) {
        ui.transferInit();
        command = ui.getCommand();
        if (command == "0") break;
        
        server.setDestAccount1(command);
        if (!server.readCommand(command)) {
            ui.inputError();
            return;
        }
        
        // ATM 获取 Server 转账账号存在性结果
        if (!server.checkTransferAccount()) {
            ui.transferAccountError();
            return;
        }
        
        ui.transferConfirm();
        command = ui.getCommand();
        server.setDestAccount2(command);
        if (!server.readCommand(command)) {
            ui.inputError();
            return;
        }
        
        // ATM 获取 Server 账号确认结果
        if (!server.confirmSecondAccount()) {
            ui.transferAccountError();
            return;
        }
        
        // ATM 获取 Server 当前余额，传递给 UI
        long long currentBalance = server.getBalance();
        ui.transferAmount(currentBalance);
        
        command = ui.getCommand();
        server.setTransferAmount(command);
        if (!server.readCommand(command)) {
            ui.inputError();
            return;
        }
        
        // ATM 获取 Server 转账结果
        if (server.checkTransferAmount()) {
            // ATM 获取 Server 新余额，传递给 UI
            long long newBalance = server.getBalance();
            ui.transferSucceeded(newBalance);
        } else {
            // ATM 获取 Server 当前余额，传递给 UI
            long long currentBalance = server.getBalance();
            ui.transferAmountError(currentBalance);
        }
        break;
    }
}

// 改密（无数据依赖，符合 test.pdf 第9点）
void ATM::changePassword() {
    while (true) {
        ui.changePSWInit();
        command = ui.getCommand();
        if (command == "0") break;
        
        server.setNewPassword1(command);
        if (server.readCommand(command)) {
            // ATM 获取 Server 新密码格式校验结果
            if (server.checkNewPassword()) {
                ui.PSWConfirm();
                command = ui.getCommand();
                server.setNewPassword2(command);
                if (server.readCommand(command)) {
                    // ATM 获取 Server 密码确认结果
                    if (server.checkSecondNewPassword()) {
                        ui.pswChangeSucceeded();
                        break;
                    } else {
                        ui.passwordSecondError();
                    }
                } else {
                    ui.inputError();
                }
            } else {
                ui.passwordLengthLimited();
            }
        } else {
            ui.inputError();
        }
    }
}

// 退出（符合 readme.pdf 第8点）
void ATM::exitATM() {
    server.exitATM();
    ui.exitATM();
    exit(0);
}
