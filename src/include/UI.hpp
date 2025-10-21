#ifndef UI_HPP
#define UI_HPP
#include <string>
using namespace std;

class UI {
public:
    void openBrowserInterface(); 
    void appInit(); 
    void inputAccount(); 
    void errorAccount(); 
    void inputPassword(); 
    void errorPassword(int timesLeft); 
    void printMainMenu(); 
    void commandError(); 
    void showBalance(long long balance, long long dailyLeft); 
    void withdrawCash(long long singleLimit, long long dailyLeft); 
    void withdrawSucceeded(long long newBalance);
    void insufficientBalance(long long currentBalance);
    void amountNotSupported(); 
    void amountDailyLimited(long long remain);
    void singleTimeAmountLimited(long long limit);
    void transferInit(); 
    void transferConfirm(); 
    void transferAmount(long long currentBalance); 
    void transferSucceeded(long long newBalance);
    void transferAccountError(); 
    void transferAmountError(long long currentBalance);
    void changePSWInit(); 
    void PSWConfirm(); 
    void pswChangeSucceeded(); 
    void passwordSecondError(); 
    void passwordLengthLimited(); 
    void inputError(); 
    void exitATM(); 
    void exitConfirm(); 
    void goBack(); 
    void accountLocked(); 
    void info(const string &s);
    void printInitMenu();
    void resetConfirm();
    void resetSucceeded();
    void resetFailed();
    string getCommand(); 
    
    // 集成ATM类功能的新方法
    void runATM(); // 运行ATM主循环
    void showMainMenu(const string& userName); // 显示主菜单
    bool processLogin(); // 处理登录流程
    void processReset(); // 处理重置流程
    void showBalanceScreen(long long balance, long long dailyLeft); // 显示余额
    bool processWithdraw(); // 处理取款流程
    bool processTransfer(); // 处理转账流程
    bool processChangePassword(); // 处理改密流程
};
#endif