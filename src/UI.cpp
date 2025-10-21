#include "UI.hpp"
#include "Server.hpp"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <fstream>
using namespace std;

// 清屏函数
static void clearScreen() {
    cout << "\033[2J\033[H";
}

// 打开浏览器界面
void UI::openBrowserInterface() {
    // 根据操作系统打开浏览器
#if defined(_WIN32) || defined(_WIN64)
    system("start \"\" \"data\\atm_ui.html\"");
#elif defined(__APPLE__)
    system("open data/atm_ui.html");
#else
    system("xdg-open data/atm_ui.html &");
#endif
}

// 获取用户输入
string UI::getCommand() {
    string line;
    getline(cin, line);
    // 移除输入中的空格和短横线
    line.erase(remove_if(line.begin(), line.end(), [](char c) { return c == ' ' || c == '-'; }), line.end());
    return line;
}

// 初始界面
void UI::appInit() {
    clearScreen();
    cout << "                    欢迎使用简易ATM\n";
    cout << "                        版本号: v1.5.0\n";
    cout << "------------------------------------------------------------\n";
    cout << "                    请选择您需要的服务:\n";
    cout << "                    1. 插入银行卡(登录)\n";
    cout << "                    2. 重置所有账户\n";
    cout << "                    3. 回到初始界面\n";
    cout << "------------------------------------------------------------\n";
    cout << "                输入选项数字并按回车键\n";
}

// 初始菜单
void UI::printInitMenu() {
    cout << "请输入选项 (1-3): ";
}

// 账户输入
void UI::inputAccount() {
    clearScreen();
    cout << "                      账户登录\n";
    cout << "------------------------------------------------------------\n";
    cout << "规则: 账户必须为19位数字(可包含空格或短横线)\n";
    cout << "请输入您的账户号码(输入0退卡主菜单):\n";
    cout << "------------------------------------------------------------\n";
    cout << "账户: ";
}

// 账户错误信息
void UI::errorAccount() {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "账户未找到或格式错误! 请重试。\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键继续...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 密码输入
void UI::inputPassword() {
    clearScreen();
    cout << "                      密码输入\n";
    cout << "------------------------------------------------------------\n";
    cout << "规则: 密码必须为6位数字\n";
    cout << "请输入您的账户密码(输入0退卡账户输入):\n";
    cout << "------------------------------------------------------------\n";
    cout << "密码: ";
}

// 密码错误信息
void UI::errorPassword(int timesLeft) {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    if (timesLeft > 0) {
        cout << "密码错误! 您还有 " << timesLeft << " 次尝试机会。\n";
    } else {
        cout << "密码错误! 您的账户已被锁定，请联系客服。\n";
    }
    cout << "------------------------------------------------------------\n";
    cout << "按任意键继续...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 主菜单
void UI::printMainMenu() {
    clearScreen();
    cout << "                      主菜单\n";
    cout << "------------------------------------------------------------\n";
    cout << "                    1. 查询余额\n";
    cout << "                    2. 取款\n";
    cout << "                    3. 转账\n";
    cout << "                    4. 修改密码\n";
    cout << "                    5. 回到初始界面\n";
    cout << "------------------------------------------------------------\n";
    cout << "请输入选项 (1-5): ";
}

// 命令错误信息
void UI::commandError() {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "无效命令! 请输入 1 到 5 之间的数字。\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键继续...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 余额查询
void UI::showBalance(long long balance, long long dailyLeft) {
    clearScreen();

    cout << "                      账户余额\n";
    cout << "------------------------------------------------------------\n";
    cout << "您的当前账户余额: " << balance << " 元\n";
    cout << "当日剩余可取金额: " << dailyLeft << " 元\n";
    cout << "------------------------------------------------------------\n";
    cout << "按回车键退卡主菜单...";
    cin.get();
}

// 取款界面
void UI::withdrawCash(long long singleLimit, long long dailyLeft) {
    clearScreen();
    cout << "                      现金取款\n";
    cout << "------------------------------------------------------------\n";
    cout << "取款规则:\n";
    cout << "  - 单笔限额: " << singleLimit << " 元\n";
    cout << "  - 当日剩余: " << dailyLeft << " 元\n";
    cout << "  - 金额必须为100的倍数\n";
    cout << "请输入取款金额:\n";
    cout << "------------------------------------------------------------\n";
    cout << "金额: ";
}

// 取款成功
void UI::withdrawSucceeded(long long balance) {
    clearScreen();
    cout << "========================================" << endl;
    cout << "           取款成功" << endl;
    cout << "           余额: " << balance << " 元" << endl;
    cout << "           数据已实时保存" << endl;
    cout << "========================================" << endl;
    cout << "按任意键继续...";
    cin.get();
}

// 余额不足
void UI::insufficientBalance(long long currentBalance) {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "余额不足! 请尝试较小金额。\n";
    cout << "当前余额: " << currentBalance << " 元\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键退卡主菜单...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 金额不支持
void UI::amountNotSupported() {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "无效金额! 金额必须为100的倍数。\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键重试...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 超出日限额
void UI::amountDailyLimited(long long remain) {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "超出日限额! 剩余可取: " << remain << " 元\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键退卡主菜单...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 超出单次限额
void UI::singleTimeAmountLimited(long long limit) {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "超出单次限额! 单次最大金额: " << limit << " 元\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键重试...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 转账初始化
void UI::transferInit() {
    clearScreen();
    cout << "                      转账功能\n";
    cout << "------------------------------------------------------------\n";
    cout << "请输入目标账户(19位数字，可含空格或短横线)\n";
    cout << "输入0取消并退卡主菜单:\n";
    cout << "------------------------------------------------------------\n";
    cout << "目标账户: ";
}

// 转账确认
void UI::transferConfirm() {
    clearScreen();
    cout << "                    确认目标账户\n";
    cout << "------------------------------------------------------------\n";
    cout << "请再次输入目标账户以确认:\n";
    cout << "------------------------------------------------------------\n";
    cout << "确认账户: ";
}

// 转账金额
void UI::transferAmount(long long currentBalance) {
    clearScreen();
    cout << "                      转账金额\n";
    cout << "------------------------------------------------------------\n";
    cout << "您的当前余额: " << currentBalance << " 元\n";
    cout << "请输入转账金额(必须为正数，输入0取消):\n";
    cout << "------------------------------------------------------------\n";
    cout << "金额: ";
}

// 转账成功
void UI::transferSucceeded(long long balance) {
    clearScreen();
    cout << "========================================" << endl;
    cout << "           转账成功" << endl;
    cout << "           余额: " << balance << " 元" << endl;
    cout << "           数据已实时保存" << endl;
    cout << "========================================" << endl;
    cout << "按任意键继续...";
    cin.get();
}

// 转账账户错误
void UI::transferAccountError() {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "目标账户错误或不匹配，或不能向自己转账! 请检查。\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键退卡主菜单...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 转账金额错误
void UI::transferAmountError(long long currentBalance) {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "转账金额错误或余额不足!\n";
    cout << "当前余额: " << currentBalance << " 元\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键退卡主菜单...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 修改密码初始化
void UI::changePSWInit() {
    clearScreen();
    cout << "                      修改密码\n";
    cout << "------------------------------------------------------------\n";
    cout << "规则: 新密码必须为6位数字\n";
    cout << "请输入新密码(输入0取消):\n";
    cout << "------------------------------------------------------------\n";
    cout << "新密码: ";
}

// 密码确认
void UI::PSWConfirm() {
    clearScreen();
    cout << "                      确认密码\n";
    cout << "------------------------------------------------------------\n";
    cout << "请再次输入新密码以确认:\n";
    cout << "------------------------------------------------------------\n";
    cout << "确认密码: ";
}

// 密码修改成功
void UI::pswChangeSucceeded() {
    clearScreen();
    cout << "========================================" << endl;
    cout << "           密码修改成功" << endl;
    cout << "           数据已实时保存" << endl;
    cout << "========================================" << endl;
    cout << "按任意键继续...";
    cin.get();
}

// 密码二次输入错误
void UI::passwordSecondError() {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "密码不匹配或与原密码相同! 请重试。\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键重试...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 密码长度限制
void UI::passwordLengthLimited() {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "无效密码! 密码必须为6位数字。\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键重试...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 输入错误
void UI::inputError() {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "无效输入! 请输入数字。\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键继续...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 退出确认界面
void UI::exitConfirm() {
    clearScreen();
    cout << "                    确认退出\n";
    cout << "------------------------------------------------------------\n";
    cout << "您确定要退出ATM系统吗?\n";
    cout << "输入YES确认退出，其他任意键取消:\n";
    cout << "------------------------------------------------------------\n";
    cout << "您的选择: ";
}

// 退卡确认界面
void UI::goBack() {
    clearScreen();
    cout << "                    退卡确认\n";
    cout << "------------------------------------------------------------\n";
    cout << "您确定要退卡上一级菜单吗?\n";
    cout << "输入YES确认退卡，其他任意键取消:\n";
    cout << "------------------------------------------------------------\n";
    cout << "您的选择: ";
}

// 账户锁定界面
void UI::accountLocked() {
    clearScreen();
    cout << "                    账户已锁定\n";
    cout << "------------------------------------------------------------\n";
    cout << "您的账户因密码错误次数过多\n";
    cout << "已被锁定，请联系客服处理。\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键退出...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 退出界面
void UI::exitATM() {
    clearScreen();
    cout << "                    感谢您的使用\n";
    cout << "                      账户已退出\n";
    cout << "------------------------------------------------------------\n";
    cout << "程序即将退出...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 通用信息显示
void UI::info(const string &s) {
    cout << "------------------------------------------------------------\n";
    cout << s << "\n";
    cout << "------------------------------------------------------------\n";
}

// 重置确认
void UI::resetConfirm() {
    clearScreen();
    cout << "                    警告: 确认重置\n";
    cout << "------------------------------------------------------------\n";
    cout << "此操作将重置所有账户到初始状态!\n";
    cout << "所有更改(余额、密码)将被覆盖。\n";
    cout << "输入\"YES\"确认重置，其他任意键取消:\n";
    cout << "------------------------------------------------------------\n";
    cout << "您的选择: ";
}

// 重置成功
void UI::resetSucceeded() {
    clearScreen();
    cout << "                      成功信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "所有账户已重置为初始状态!\n";
    cout << "初始账户:\n";
    cout << "  1. 1111111111111111111 (Tom) - 密码:123456, 余额:10000\n";
    cout << "  2. 2222222222222222222 (Jerry) - 密码:654321, 余额:10000\n";
    cout << "  3. 3333333333333333333 (Bob) - 密码:123456, 余额:10000\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键退卡初始选项...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 重置失败
void UI::resetFailed() {
    clearScreen();
    cout << "                      错误信息\n";
    cout << "------------------------------------------------------------\n";
    cout << "重置账户失败! 请检查数据文件权限。\n";
    cout << "数据文件路径: ./data/userinfo.txt\n";
    cout << "------------------------------------------------------------\n";
    cout << "按任意键退卡初始选项...\n";
    cout << "按回车键继续...";
    cin.get();
}

// 运行ATM主循环
void UI::runATM() {
    // 这个方法将在Web版本中被JavaScript替代
}

// 显示主菜单
void UI::showMainMenu(const string& userName) {
    // 这个方法将在Web版本中被JavaScript替代
}

// 处理登录流程
bool UI::processLogin() {
    // 这个方法将在Web版本中被JavaScript替代
    return false;
}

// 处理重置流程
void UI::processReset() {
    // 这个方法将在Web版本中被JavaScript替代
}

// 显示余额
void UI::showBalanceScreen(long long balance, long long dailyLeft) {
    // 这个方法将在Web版本中被JavaScript替代
}

// 处理取款流程
bool UI::processWithdraw() {
    // 这个方法将在Web版本中被JavaScript替代
    return false;
}

// 处理转账流程
bool UI::processTransfer() {
    // 这个方法将在Web版本中被JavaScript替代
    return false;
}

// 处理改密流程
bool UI::processChangePassword() {
    // 这个方法将在Web版本中被JavaScript替代
    return false;
}