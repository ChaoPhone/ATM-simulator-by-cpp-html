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
    void showBalance(long long balance); 
    void withdrawCash(); 
    void withdrawSucceeded(); 
    void insufficientBalance(); 
    void amountNotSupported(); 
    void amountDailyLimited(long long remain); 
    void singleTimeAmountLimited(long long limit); 
    void transferInit(); 
    void transferConfirm(); 
    void transferAmount(); 
    void transferSucceeded(); 
    void transferAccountError(); 
    void transferAmountError(); 
    void changePSWInit(); 
    void PSWConfirm(); 
    void pswChangeSucceeded(); 
    void passwordSecondError(); 
    void passwordLengthLimited(); 
    void inputError(); 
    void exitATM(); 
    void info(const std::string &s);
    string getCommand(); 
};

#endif