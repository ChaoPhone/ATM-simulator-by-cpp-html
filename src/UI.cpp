#include "UI.hpp"
#include <iostream>
#include <algorithm>
using namespace std;

// 清屏（符合命令行界面要求，readme.pdf 第1点）
static void clearScreen() {
    cout << "\033[2J\033[H";
}

// 读取输入（符合 test.pdf 第1-2点“输入处理逻辑”）
string UI::getCommand() {
    string line;
    getline(cin, line);
    return line;
}

// 初始化界面（放大 UI，符合任务书.pdf“界面友好”要求）
void UI::appInit() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                      WELCOME TO SIMPLE ATM                    \n";
    cout << "                          VERSION: v0.3.0                     \n";
    cout << "==============================================================\n";
    cout << "                      Please select an option:                 \n";
    cout << "                      1. Insert Bank Card (Login)              \n";
    cout << "                      2. Reset All Accounts to Initial State   \n";
    cout << "                      3. Exit ATM                              \n";
    cout << "==============================================================\n";
}

// 初始化菜单（符合新增重置功能要求，readme.pdf 第5点）
void UI::printInitMenu() {
    cout << "Enter your choice (1-3): ";
}

// 账号输入（符合 test.pdf 第2-3点“账号输入格式提示”）
void UI::inputAccount() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                        ACCOUNT INPUT                          \n";
    cout << "==============================================================\n";
    cout << "Rules: Account must be 19 digits (spaces/dashes allowed)       \n";
    cout << "Enter account number (enter 0 to return to main option):      \n";
    cout << "==============================================================\n";
    cout << "Account: ";
}

// 账号错误提示（符合 test.pdf 第2点“账号不存在提示”）
void UI::errorAccount() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Account not found or invalid format! Please try again.\n";
    cout << "==============================================================\n";
    cout << "Press any key to continue...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 密码输入（符合 test.pdf 第4点“密码输入提示”）
void UI::inputPassword() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                        PASSWORD INPUT                         \n";
    cout << "==============================================================\n";
    cout << "Rules: Password must be 6 digits                              \n";
    cout << "Enter password (enter 0 to return to account input):          \n";
    cout << "==============================================================\n";
    cout << "Password: ";
}

// 密码错误提示（符合 test.pdf 第4点“密码错误3次锁定”）
void UI::errorPassword(int timesLeft) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    if (timesLeft > 0) {
        cout << "Wrong password! You have " << timesLeft << " attempt(s) left.\n";
    } else {
        cout << "Wrong password! Your account is locked. Contact support.\n";
    }
    cout << "==============================================================\n";
    cout << "Press any key to continue...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 主菜单（符合 test.pdf 第5点“主菜单选项”）
void UI::printMainMenu() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          MAIN MENU                            \n";
    cout << "==============================================================\n";
    cout << "                      1. View My Balance                      \n";
    cout << "                      2. Withdraw Cash                        \n";
    cout << "                      3. Transfer Funds                       \n";
    cout << "                      4. Change Password                      \n";
    cout << "                      5. Exit ATM                             \n";
    cout << "==============================================================\n";
    cout << "Note: Enter 0 to logout and return to initial option          \n";
    cout << "==============================================================\n";
    cout << "Enter your choice (1-5): ";
}

// 命令错误提示（符合 test.pdf 第5点“无效命令提示”）
void UI::commandError() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Invalid command! Please enter a number between 1 and 5.\n";
    cout << "==============================================================\n";
    cout << "Press any key to continue...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 余额查询（需传递“余额”“单日剩余额”，符合 readme.pdf 第4点“余额显示”）
void UI::showBalance(long long balance, long long dailyLeft) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ACCOUNT BALANCE                      \n";
    cout << "==============================================================\n";
    cout << "Your current balance: " << balance << " Yuan\n";
    cout << "Daily remaining withdraw limit: " << dailyLeft << " Yuan\n"; // 使用参数传递的数据
    cout << "==============================================================\n";
    cout << "Press any key to return to main menu...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 取款界面（需传递“单笔限额”“单日剩余额”，符合 readme.pdf 第5点“取款限制”）
void UI::withdrawCash(long long singleLimit, long long dailyLeft) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          WITHDRAW CASH                        \n";
    cout << "==============================================================\n";
    cout << "Rules:                                                        \n";
    cout << "  - Single limit: " << singleLimit << " Yuan\n"; // 使用参数传递的单笔限额
    cout << "  - Daily remaining: " << dailyLeft << " Yuan\n"; // 使用参数传递的单日剩余额
    cout << "  - Amount must be a multiple of 100                          \n";
    cout << "Enter amount (enter 0 to return to main menu):                \n";
    cout << "==============================================================\n";
    cout << "Amount: ";
}

// 取款成功（需传递新余额，符合 test.pdf 第7点“取款成功提示”）
void UI::withdrawSucceeded(long long newBalance) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          SUCCESS MESSAGE                      \n";
    cout << "==============================================================\n";
    cout << "Withdrawal succeeded! Please take your cash.\n";
    cout << "New balance: " << newBalance << " Yuan\n"; // 使用参数传递的新余额
    cout << "==============================================================\n";
    cout << "Press any key to return to main menu...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 余额不足（需传递当前余额，符合 test.pdf 第7点“余额不足提示”）
void UI::insufficientBalance(long long currentBalance) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Insufficient balance! Please try a smaller amount.\n";
    cout << "Current balance: " << currentBalance << " Yuan\n"; // 使用参数传递的余额
    cout << "==============================================================\n";
    cout << "Press any key to return to main menu...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 金额非100倍数（符合 readme.pdf 第5点“取款倍数限制”）
void UI::amountNotSupported() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Invalid amount! Amount must be a multiple of 100.\n";
    cout << "==============================================================\n";
    cout << "Press any key to try again...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 单日限额不足（需传递剩余额度，符合 test.pdf 第7点“单日限额提示”）
void UI::amountDailyLimited(long long remain) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Daily limit exceeded! Remaining daily withdrawable: " << remain << " Yuan\n"; // 使用参数
    cout << "==============================================================\n";
    cout << "Press any key to return to main menu...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 单笔限额不足（需传递单笔限额，符合 test.pdf 第7点“单笔限额提示”）
void UI::singleTimeAmountLimited(long long limit) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Single-transaction limit exceeded! Max per transaction: " << limit << " Yuan\n"; // 使用参数
    cout << "==============================================================\n";
    cout << "Press any key to try again...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 转账初始化（符合 test.pdf 第8点“转账账号输入”）
void UI::transferInit() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          TRANSFER FUNDS                       \n";
    cout << "==============================================================\n";
    cout << "Enter destination account (19 digits, spaces/dashes allowed)  \n";
    cout << "Enter 0 to cancel and return to main menu:                    \n";
    cout << "==============================================================\n";
    cout << "Destination Account: ";
}

// 转账确认（符合 test.pdf 第8点“两次输入账号”）
void UI::transferConfirm() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          CONFIRM DESTINATION                  \n";
    cout << "==============================================================\n";
    cout << "Please re-enter destination account to confirm:               \n";
    cout << "==============================================================\n";
    cout << "Confirm Account: ";
}

// 转账金额（需传递当前余额，符合 readme.pdf 第6点“转账金额限制”）
void UI::transferAmount(long long currentBalance) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          TRANSFER AMOUNT                      \n";
    cout << "==============================================================\n";
    cout << "Your current balance: " << currentBalance << " Yuan\n"; // 使用参数传递的余额
    cout << "Enter transfer amount (must be positive, enter 0 to cancel):  \n";
    cout << "==============================================================\n";
    cout << "Amount: ";
}

// 转账成功（需传递新余额，符合 test.pdf 第8点“转账成功提示”）
void UI::transferSucceeded(long long newBalance) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          SUCCESS MESSAGE                      \n";
    cout << "==============================================================\n";
    cout << "Transfer completed successfully!\n";
    cout << "New balance: " << newBalance << " Yuan\n"; // 使用参数传递的新余额
    cout << "==============================================================\n";
    cout << "Press any key to return to main menu...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 转账账号错误（符合 test.pdf 第8点“账号错误提示”）
void UI::transferAccountError() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Destination account error or mismatch! Please check.\n";
    cout << "==============================================================\n";
    cout << "Press any key to return to main menu...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 转账金额错误（需传递当前余额，符合 test.pdf 第8点“金额错误提示”）
void UI::transferAmountError(long long currentBalance) {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Invalid transfer amount or insufficient balance!\n";
    cout << "Current balance: " << currentBalance << " Yuan\n"; // 使用参数传递的余额
    cout << "==============================================================\n";
    cout << "Press any key to return to main menu...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 改密初始化（符合 test.pdf 第9点“改密输入提示”）
void UI::changePSWInit() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          CHANGE PASSWORD                      \n";
    cout << "==============================================================\n";
    cout << "Rule: New password must be 6 digits                           \n";
    cout << "Enter new password (enter 0 to cancel):                       \n";
    cout << "==============================================================\n";
    cout << "New Password: ";
}

// 密码确认（符合 test.pdf 第9点“两次输入密码”）
void UI::PSWConfirm() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          CONFIRM PASSWORD                     \n";
    cout << "==============================================================\n";
    cout << "Re-enter new password to confirm:                            \n";
    cout << "==============================================================\n";
    cout << "Confirm Password: ";
}

// 改密成功（符合 test.pdf 第9点“改密成功提示”）
void UI::pswChangeSucceeded() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          SUCCESS MESSAGE                      \n";
    cout << "==============================================================\n";
    cout << "Password changed successfully!\n";
    cout << "Please use new password to login next time.\n";
    cout << "==============================================================\n";
    cout << "Press any key to return to main menu...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 两次密码不一致（符合 test.pdf 第9点“密码不一致提示”）
void UI::passwordSecondError() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Passwords do not match! Please try again.\n";
    cout << "==============================================================\n";
    cout << "Press any key to try again...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 密码格式错误（符合 test.pdf 第9点“密码格式提示”）
void UI::passwordLengthLimited() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Invalid password! Password must be 6 digits.\n";
    cout << "==============================================================\n";
    cout << "Press any key to try again...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 输入错误（符合 test.pdf 第2点“无效输入提示”）
void UI::inputError() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Invalid input! Please enter numbers only.\n";
    cout << "==============================================================\n";
    cout << "Press any key to continue...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 退出界面（符合 readme.pdf 第8点“退出提示”）
void UI::exitATM() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                        THANK YOU FOR USING                    \n";
    cout << "                          ACCOUNT QUITTED                     \n";
    cout << "==============================================================\n";
    cout << "Press any key to close...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 通用信息提示（符合任务书.pdf“界面友好”要求）
void UI::info(const string &s) {
    cout << "==============================================================\n";
    cout << s << "\n";
    cout << "==============================================================\n";
}

// 重置确认（符合新增重置功能，readme.pdf 第5点“数据重置”）
void UI::resetConfirm() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                      WARNING: RESET CONFIRM                   \n";
    cout << "==============================================================\n";
    cout << "This operation will reset ALL accounts to initial state!      \n";
    cout << "All changes (balance, password) will be overwritten.          \n";
    cout << "Enter 'YES' to confirm, others to cancel:                     \n";
    cout << "==============================================================\n";
    cout << "Your choice: ";
}

// 重置成功（符合新增重置功能，readme.pdf 第5点“数据重置”）
void UI::resetSucceeded() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          SUCCESS MESSAGE                      \n";
    cout << "==============================================================\n";
    cout << "All accounts have been reset to initial state!\n";
    cout << "Initial accounts:                                             \n";
    cout << "  1. 1111111111111111111 (Tom) - PWD:123456, BAL:10000\n";
    cout << "  2. 2222222222222222222 (Jerry) - PWD:654321, BAL:10000\n";
    cout << "  3. 3333333333333333333 (Bob) - PWD:123456, BAL:10000\n";
    cout << "==============================================================\n";
    cout << "Press any key to return to initial option...\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// 重置失败（符合新增重置功能，readme.pdf 第5点“数据重置”）
void UI::resetFailed() {
    clearScreen();
    cout << "==============================================================\n";
    cout << "                          ERROR MESSAGE                        \n";
    cout << "==============================================================\n";
    cout << "Failed to reset accounts! Please check data file permission.\n";
    cout << "Data file path: ./data/userinfo.txt                           \n";
    cout << "==============================================================\n";
    cout << "Press any key to return to initial option...\n";
    cout << "Press Enter to continue...";
    cin.get();
}