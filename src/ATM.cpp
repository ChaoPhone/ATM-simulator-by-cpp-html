#include <iostream>
#include <string>
#include "ATM.hpp"
#include "UI.hpp"
#include "Server.hpp"
using namespace std;

// 构造函数
ATM::ATM() : shouldExitToInit(false) {
    // 初始化标志位
}

// 主循环
void ATM::run() {
    while (true) {
        ui.appInit();
        ui.printInitMenu();
        command = ui.getCommand();
        
        // 处理初始化菜单
        if (command == "web") {
            // 打开网页版界面
            ui.openBrowserInterface();
            continue;
        } else if (command == "1") {
            // 登录流程
            while (true) {
                ui.inputAccount();
                command = ui.getCommand();
                if (command == "0") break; // 退卡初始化菜单
                
                // ATM 获取 Server 账号格式校验结果
                if (!server.isAccountFormatValidInput(command)) {
                    ui.info("账号格式错误，请重试。");
                    continue;
                }
                server.setAccount(command);
                
                // ATM 获取 Server 账号存在性结果
                if (server.readCommand(command) && server.checkAccount()) {
                    // 检查账户是否被锁定
                    if (server.isAccountLocked()) {
                        ui.info("账户已被锁定，请联系客服。");
                        continue;
                    }
                    
                    bool loginSuccess = false;
                    // 密码验证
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
                                if (timesLeft == 0) {
                                    ui.info("密码错误次数已达上限，账户已被锁定。");
                                    break;
                                }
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
                        ui.accountLocked(); // 显示账户锁定界面
                        return; // 回到初始界面
                    }
                } else {
                    ui.errorAccount();
                }
            }
        } else if (command == "2") {
            // 重置流程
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
                ui.info("重置操作已取消。");
                system("read -n 1 -s -p \"按任意键继续...\"");
            }
        } else if (command == "3") {
            // 退出确认
            ui.exitConfirm();
            command = ui.getCommand();
            if (command == "YES") {
                exitATM();
            } else {
                ui.info("已取消退出操作。");
            }
        } else {
            ui.commandError();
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
                ui.info("欢迎您 " + userName + "!");
            }
            ui.printMainMenu();
            command = ui.getCommand();
            
            if (command == "0") {
                // 处理退卡功能
                ui.goBack();
                string backCommand = ui.getCommand();
                if (backCommand == "YES") {
                    ui.info("已退卡到初始界面。");
                    return; // 退卡到初始界面
                }
            }
            
            // ATM 获取 Server 命令校验结果
            if (server.readCommand(command)) {
                int choice = server.checkMainMenuCommand(command);
                switch (choice) {
                    case 1: balance(); break;    // 余额查询
                    case 2: withdraw(); break;   // 取款
                    case 3: transfer(); break;   // 转账
                    case 4: changePassword(); break; // 改密
                    case 5: // 退出
                        ui.exitConfirm();
                        command = ui.getCommand();
                        if (command == "YES") {
                            exitATM();
                        } else {
                            ui.info("已取消退出操作。退卡主菜单。");
                        }
                        break;
                    default: ui.commandError(); break;
                }
            } else {
                ui.inputError();
            }
            
            // 检查是否需要退出到初始界面
            if (shouldExitToInit) {
                shouldExitToInit = false; // 重置标志位
                ui.exitATM(); // 显示退出界面
                return; // 退卡到初始界面
            }
        } catch (...) {
            ui.info("发生未知错误。");
            return;
        }
    }
}

// 余额查询
void ATM::balance() {
    // ATM 从 Server 获取"余额"和"单日剩余额"
    long long balance = server.getBalance();
    long long dailyLeft = server.getDailyWithdrawAmountLeft();
    // 传递数据给 UI
    ui.showBalance(balance, dailyLeft);
    
    // 添加退卡确认功能
    ui.goBack();
    string backCommand = ui.getCommand();
    if (backCommand == "YES") {
        ui.info("正在退卡主菜单...");
    }
}

// 取款
void ATM::withdraw() {
    while (true) {
        // ATM 从 Server 获取"单笔限额"和"单日剩余额"
        long long singleLimit = server.getSingleTimeLimited();
        long long dailyLeft = server.getDailyWithdrawAmountLeft();
        // 传递数据给 UI
        ui.withdrawCash(singleLimit, dailyLeft);
        
        command = ui.getCommand();
        if (command == "0") {
            // 处理退卡功能
            ui.goBack();
            string backCommand = ui.getCommand();
            if (backCommand == "YES") {
                return; // 退卡到主菜单
            } else {
                continue; // 继续当前功能
            }
        }
        server.setWithdrawAmount(command);
        if (server.readCommand(command)) {
            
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

// 转账
void ATM::transfer() {
    while (true) {
        ui.transferInit();
        command = ui.getCommand();
        if (command == "0") {
            // 处理退卡功能
            ui.goBack();
            string backCommand = ui.getCommand();
            if (backCommand == "YES") {
                return; // 退卡到主菜单
            } else {
                continue; // 继续当前功能
            }
        }
        
        server.setDestAccount1(command);
        if (!server.readCommand(command)) {
            ui.inputError();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        // ATM 获取 Server 转账账号存在性结果
        if (!server.checkTransferAccount()) {
            ui.transferAccountError();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        ui.transferConfirm();
        command = ui.getCommand();
        server.setDestAccount2(command);
        if (!server.readCommand(command)) {
            ui.inputError();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        // ATM 获取 Server 账号确认结果
        if (!server.confirmSecondAccount()) {
            ui.transferAccountError();
            continue; // 改为continue而不是return，允许用户重新输入
        }
        
        // ATM 获取 Server 当前余额，传递给 UI
        long long currentBalance = server.getBalance();
        ui.transferAmount(currentBalance);
        
        command = ui.getCommand();
        server.setTransferAmount(command);
        if (!server.readCommand(command)) {
            ui.inputError();
            continue; // 改为continue而不是return，允许用户重新输入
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

// 改密
void ATM::changePassword() {
    while (true) {
        ui.changePSWInit();
        command = ui.getCommand();
        if (command == "0") {
            // 处理退卡功能
            ui.goBack();
            string backCommand = ui.getCommand();
            if (backCommand == "YES") {
                return; // 退卡到主菜单
            } else {
                continue; // 继续当前功能
            }
        }
        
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
                        // 重新加载用户数据以确保密码修改已生效
                        server.reloadUserData();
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

// 退出到初始菜单
void ATM::ExitToInitMenu() {
    exitATM();
}

// 退出程序
void ATM::exitATM() {
    server.exitATM();
    ui.exitATM();
    exit(0);
}