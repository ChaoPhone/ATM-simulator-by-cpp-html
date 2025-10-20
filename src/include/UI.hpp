// UI.hpp
#ifndef UI_HPP
#define UI_HPP
#include <string>
using namespace std;

class UI {
public:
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
    void info(const string &s);
    void printInitMenu();
    void resetConfirm();
    void resetSucceeded();
    void resetFailed();
    string getCommand(); 
};
#endif