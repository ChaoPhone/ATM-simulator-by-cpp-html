#include <iostream>
#include <string>
#include "ATM.hpp"
#include "Server.hpp"
using namespace std;

// 构造函数
ATM::ATM() : shouldExitToInit(false) {
    // 初始化标志位
}

// 主循环
void ATM::run() {
    while (true) {
        server.appInit();
        server.printInitMenu();
        command = server.getCommand();
        
        // 处理初始化菜单
        if (command == "web") {
            // 打开网页版界面
            // 这里我们不再需要UI类，直接使用system调用来打开浏览器
#if defined(_WIN32) || defined(_WIN64)
            system("start \"\" \"data\\atm_ui.html\"");
#elif defined(__APPLE__)
            system("open data/atm_ui.html");
#else
            system("xdg-open data/atm_ui.html &");
#endif
            continue;
        } else if (command == "1") {
            // 登录流程
            while (true) {
                server.inputAccount();
                command = server.getCommand();
                if (command == "0") break; // 退卡初始化菜单
                
                // ATM 获取 Server 账号格式校验结果
                if (!server.isAccountFormatValidInput(command)) {
                    server.info("账号格式错误，请重试。");
                    continue;
                }
                server.setAccount(command);
                
                // ATM 获取 Server 账号存在性结果
                if (server.readCommand(command) && server.checkAccount()) {
                    // 检查账户是否被锁定
                    if (server.isAccountLocked()) {
                        server.info("账户已被锁定，请联系客服。");
                        continue;
                    }
                    
                    bool loginSuccess = false;
                    // 密码验证
                    while (server.getPasswordTimesLeft() > 0) {
                        server.inputPassword();
                        command = server.getCommand();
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
                                if (timesLeft == 0) {
                                    server.info("密码错误次数已达上限，账户已被锁定。");
                                    break;
                                }
                            }
                        }
                    }
                    if (loginSuccess) {
                        mainMenu(); // 进入主菜单
                        break;
                    } else if (server.getPasswordTimesLeft() == 0) {
                        server.info("密码错误次数已达上限，账户已被锁定。");
                        return; // 回到初始界面
                    }
                } else {
                    server.info("账户未找到或格式错误! 请重试。");
                    // 跨平台等待输入实现
                    cin.get();
                }
            }
        } else if (command == "2") {
            // 重置流程
            server.info("此操作将重置所有账户到初始状态!\n所有更改(余额、密码)将被覆盖。\n输入\"YES\"确认重置，其他任意键取消:");
            command = server.getCommand();
            if (command == "YES") {
                // ATM 获取 Server 重置结果，传递给 UI
                if (server.resetAllAccounts()) {
                    server.info("所有账户已重置为初始状态!");
                } else {
                    server.info("重置账户失败! 请检查数据文件权限。");
                }
            } else {
                server.info("重置操作已取消。");
            }
            // 跨平台等待输入实现
            cin.get();
        } else if (command == "3") {
            // 退出确认
            server.info("您确定要退出ATM系统吗?\n输入YES确认退出，其他任意键取消:");
            command = server.getCommand();
            if (command == "YES") {
                exitATM();
            } else {
                server.info("已取消退出操作。");
            }
        }
    }
}

// 主菜单
void ATM::mainMenu() {
    while (true) {
        try {
            // ATM 获取 Server 当前用户名，传递给 UI
            string userName = server.getCurrentUserName();
            if (!userName.empty()) {
                server.info("欢迎您 " + userName + "!");
            }
            server.printMainMenu();
            command = server.getCommand();
            
            // ATM 获取 Server 命令校验结果
            if (server.readCommand(command)) {
                int choice = server.checkMainMenuCommand(command);
                switch (choice) {
                    case 1: balance(); break;    // 余额查询
                    case 2: withdraw(); break;   // 取款
                    case 3: transfer(); break;   // 转账
                    case 4: changePassword(); break; // 改密
                    case 5: // 退出
                        server.info("您确定要退出ATM系统吗?\n输入YES确认退出，其他任意键取消:");
                        command = server.getCommand();
                        if (command == "YES") {
                            exitATM();
                        } else {
                            server.info("已取消退出操作。退卡主菜单。");
                        }
                        break;
                }
            }
            
            // 检查是否需要退出到初始界面
            if (shouldExitToInit) {
                shouldExitToInit = false; // 重置标志位
                server.exitATM(); // 显示退出界面
                return; // 退卡到初始界面
            }
        } catch (...) {
            server.info("发生未知错误。");
            return;
        }
    }
}

// 余额查询
void ATM::balance() {
    // ATM 从 Server 获取"余额"和"单日剩余额"
    long long balance = server.getBalance();
    long long dailyLeft = server.getDailyWithdrawAmountLeft();
    // 显示余额信息
    server.info("您的当前账户余额: " + to_string(balance) + " 元\n当日剩余可取金额: " + to_string(dailyLeft) + " 元");
    
    // 添加退卡确认功能
    server.info("按回车键退卡主菜单...");
    cin.get();
}

// 取款
void ATM::withdraw() {
    while (true) {
        // ATM 从 Server 获取"单笔限额"和"单日剩余额"
        long long singleLimit = server.getSingleTimeLimited();
        long long dailyLeft = server.getDailyWithdrawAmountLeft();
        // 显示取款信息
        server.info("取款规则:\n  - 单笔限额: " + to_string(singleLimit) + " 元\n  - 当日剩余: " + to_string(dailyLeft) + " 元\n  - 金额必须为100的倍数\n请输入取款金额:");
        
        command = server.getCommand();
        if (command == "0") {
            return; // 退卡到主菜单
        }
        server.setWithdrawAmount(command);
        if (server.readCommand(command)) {
            
            // ATM 获取 Server 取款校验结果
            int status = server.checkWithdrawAmount();
            if (status == 1) {
                // ATM 获取 Server 新余额，传递给 UI
                long long newBalance = server.getBalance();
                server.info("取款成功\n余额: " + to_string(newBalance) + " 元\n数据已实时保存");
                break;
            } else if (status == 2) {
                // ATM 获取 Server 当前余额，传递给 UI
                long long currentBalance = server.getBalance();
                server.info("余额不足! 请尝试较小金额。\n当前余额: " + to_string(currentBalance) + " 元");
                break;
            } else if (status == 3) {
                server.info("无效金额! 金额必须为100的倍数。");
            } else if (status == 4) {
                // ATM 获取 Server 剩余额度，传递给 UI
                long long remain = server.getDailyWithdrawAmountLeft();
                server.info("超出日限额! 剩余可取: " + to_string(remain) + " 元");
                break;
            } else if (status == 5) {
                // ATM 获取 Server 单笔限额，传递给 UI
                long long limit = server.getSingleTimeLimited();
                server.info("超出单次限额! 单次最大金额: " + to_string(limit) + " 元");
            }
        }
    }
    cin.get();
}

// 转账
void ATM::transfer() {
    while (true) {
        server.info("请输入目标账户(19位数字，可含空格或短横线)\n输入0取消并退卡主菜单:");
        command = server.getCommand();
        if (command == "0") {
            return; // 退卡到主菜单
        }
        
        server.setDestAccount1(command);
        if (!server.readCommand(command)) {
            server.info("无效输入! 请输入数字。");
            cin.get();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        // ATM 获取 Server 转账账号存在性结果
        if (!server.checkTransferAccount()) {
            server.info("目标账户错误或不匹配，或不能向自己转账! 请检查。");
            cin.get();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        server.info("请再次输入目标账户以确认:");
        command = server.getCommand();
        server.setDestAccount2(command);
        if (!server.readCommand(command)) {
            server.info("无效输入! 请输入数字。");
            cin.get();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        // ATM 获取 Server 账号确认结果
        if (!server.confirmSecondAccount()) {
            server.info("目标账户错误或不匹配，或不能向自己转账! 请检查。");
            cin.get();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        // ATM 获取 Server 当前余额，传递给 UI
        long long currentBalance = server.getBalance();
        server.info("您的当前余额: " + to_string(currentBalance) + " 元\n请输入转账金额(必须为正数，输入0取消):");
        
        command = server.getCommand();
        server.setTransferAmount(command);
        if (!server.readCommand(command)) {
            server.info("无效输入! 请输入数字。");
            cin.get();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        // ATM 获取 Server 转账结果
        if (server.checkTransferAmount()) {
            // ATM 获取 Server 新余额，传递给 UI
            long long newBalance = server.getBalance();
            server.info("转账成功\n余额: " + to_string(newBalance) + " 元\n数据已实时保存");
        } else {
            // ATM 获取 Server 当前余额，传递给 UI
            long long currentBalance = server.getBalance();
            server.info("转账金额错误或余额不足!\n当前余额: " + to_string(currentBalance) + " 元");
        }
        break;
    }
    cin.get();
}

// 改密
void ATM::changePassword() {
    while (true) {
        server.info("规则: 新密码必须为6位数字\n请输入新密码(输入0取消):");
        command = server.getCommand();
        if (command == "0") {
            return; // 退卡到主菜单
        }
        
        server.setNewPassword1(command);
        if (server.readCommand(command)) {
            // ATM 获取 Server 新密码格式校验结果
            if (server.checkNewPassword()) {
                server.info("请再次输入新密码以确认:");
                command = server.getCommand();
                server.setNewPassword2(command);
                if (server.readCommand(command)) {
                    // ATM 获取 Server 密码确认结果
                    if (server.checkSecondNewPassword()) {
                        server.info("密码修改成功\n数据已实时保存");
                        // 重新加载用户数据以确保密码修改已生效
                        server.reloadUserData();
                        break;
                    } else {
                        server.info("密码不匹配或与原密码相同! 请重试。");
                    }
                } else {
                    server.info("无效输入! 请输入数字。");
                }
            } else {
                server.info("无效密码! 密码必须为6位数字。");
            }
        } else {
            server.info("无效输入! 请输入数字。");
        }
        cin.get();
    }
    cin.get();
}

// 退出到初始菜单
void ATM::ExitToInitMenu() {
    exitATM();
}

// 退出程序
void ATM::exitATM() {
    server.exitATM();
    exit(0);
}