#include "UI.hpp"
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using std::string;
using std::cout;
using std::cin;
using std::getline;

// 清屏（ANSI），尽量跨终端
static void clearScreen() {
    cout << "\033[2J\033[H";
}

// 读取一行命令（不做去首尾空白）
string UI::getCommand() {
    string line;
    if (!std::getline(cin, line)) return string();
    return line;  // 保留原输入，不去首尾空白  
}

// 应用初始化显示
void UI::appInit() {
    clearScreen();
    cout << "==============================\n";
    cout << "   Welcome to Simple ATM      \n";
    cout << "   Version: v0.24             \n";
    cout << "==============================\n\n";
}

// 提示输入账号
void UI::inputAccount() {
    cout << "Enter account number (spaces/dashes allowed, enter 0 to exit): ";
}

// 提示输入密码
void UI::inputPassword() {
    cout << "Enter 6-digit password (enter 0 to exit): ";
}

// 密码错误提示（显示剩余次数）
void UI::errorPassword(int timesLeft) {
    if (timesLeft > 0) {
        cout << "Wrong password. " << timesLeft << " attempt(s) left.\n";
    } else {
        cout << "Wrong password. Your account is locked. Contact support.\n";
    }
}

// 通用输入错误提示
void UI::inputError() {
    cout << "Invalid input. Please enter numbers only.\n";
}

// 账号错误提示
void UI::errorAccount() {
    cout << "Account not found or invalid format. Please try again.\n";
}

// 打印主菜单
void UI::printMainMenu() {
    clearScreen();
    cout << "---- Main Menu ----\n";
    cout << "1. View balance\n";
    cout << "2. Withdraw cash\n";
    cout << "3. Transfer\n";
    cout << "4. Change password\n";
    cout << "5. Exit\n";
    cout << "(Enter 0 to logout and return to account input)\n";
    cout << "Select option: ";
}

// 命令错误提示
void UI::commandError() {
    cout << "Invalid command. Please enter a number between 1 and 5.\n";
}

// 显示余额
void UI::showBalance(long long bal) {
    clearScreen();
    cout << "****************************\n";
    cout << "*  BALANCE                 *\n";
    cout << "*  Your balance: " << bal << " yuan\n";
    cout << "****************************\n";
}

// 取款提示
void UI::withdrawCash() {
    clearScreen();
    cout << "---- Withdraw ----\n";
    cout << "Enter amount (multiple of 100). Enter 0 to go back: ";
}

// 取款成功提示
void UI::withdrawSucceeded() {
    cout << "Withdrawal succeeded. Please take your cash.\n";
}

// 余额不足提示
void UI::insufficientBalance() {
    cout << "Insufficient balance. Please try a smaller amount.\n";
}

// 金额不被支持提示
void UI::amountNotSupported() {
    cout << "Invalid amount. Amount must be a multiple of 100.\n";
}

// 单日限额提示
void UI::amountDailyLimited(long long remain) {
    cout << "Daily limit exceeded. Remaining daily withdrawable: " << remain << " yuan\n";
}

// 单笔限额提示
void UI::singleTimeAmountLimited(long long limit) {
    cout << "Single-transaction limit exceeded. Max per transaction: " << limit << " yuan\n";
}

// 转账初始化提示
void UI::transferInit() {
    clearScreen();
    cout << "---- Transfer ----\n";
    cout << "Enter destination account (enter 0 to cancel): ";
}

// 转账确认提示
void UI::transferConfirm() {
    cout << "Please re-enter destination account to confirm: ";
}

// 转账金额提示
void UI::transferAmount() {
    cout << "Enter transfer amount (enter 0 to cancel): ";
}

// 转账成功提示
void UI::transferSucceeded() {
    cout << "Transfer completed successfully.\n";
}

// 目标账号错误提示
void UI::transferAccountError() {
    cout << "Destination account error or mismatch. Please try again.\n";
}

// 转账金额错误提示
void UI::transferAmountError() {
    cout << "Invalid transfer amount or insufficient balance.\n";
}

// 修改密码初始化提示
void UI::changePSWInit() {
    clearScreen();
    cout << "---- Change Password ----\n";
    cout << "Enter new 6-digit password (enter 0 to cancel): ";
}

// 确认密码提示
void UI::PSWConfirm() {
    cout << "Re-enter new password to confirm: ";
}

// 密码修改成功提示
void UI::pswChangeSucceeded() {
    cout << "Password changed successfully.\n";
}

// 两次密码不一致提示
void UI::passwordSecondError() {
    cout << "Passwords do not match. Please try again.\n";
}

// 密码格式限制提示
void UI::passwordLengthLimited() {
    cout << "Invalid password. Password must be 6 digits.\n";
}

// 退出 ATM 提示
void UI::exitATM() {
    clearScreen();
    cout << "Goodbye. Thank you for using the ATM.\n";
}

// 通用信息提示（由 ATM 调用）
void UI::info(const string &s) {
    cout << s << "\n";
}