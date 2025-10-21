#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <fstream>

class Server {
private:
    std::string account;
    std::string password;
    std::string newPsw1, newPsw2;
    std::string destAccount1, destAccount2;
    long long amount;
    int pswErrorTimes;

    struct UserData {
        std::string name;
        std::string idCard;
        std::string psw;
        long long balance;
        long long dailyLeft;
        bool isLocked;  // 账户是否被锁定
    } currentUser;

    const long long SINGLE_LIMIT = 2000;
    const long long DAILY_LIMIT = 5000;
    const std::string DATA_PATH = "./data/userinfo.txt";
    const std::string MODIFIED_DATA_PATH = "./data/userinfo_modified.txt";

    bool loadUserData();
    void saveUserData();
    void saveUserDataAfterPassword();
    bool isNumber(const std::string& s);
    bool loadModifiedUserData();
    void saveModifiedUserData();

public:
    Server();
    void setAccount(const std::string& acc);
    bool checkAccount();
    void setPassword(const std::string& psw);
    bool checkPassword();
    int getPasswordTimesLeft();
    int checkMainMenuCommand();
    long long getBalance();
    void setWithdrawAmount(const std::string& amt);
    int checkWithdrawAmount();
    long long getDailyWithdrawAmountLeft();
    long long getSingleTimeLimited();
    void setDestAccount1(const std::string& acc);
    void setDestAccount2(const std::string& acc);
    bool checkTransferAccount();
    bool confirmSecondAccount();
    void setTransferAmount(const std::string& amt);
    bool checkTransferAmount();
    void setNewPassword1(const std::string& psw);
    void setNewPassword2(const std::string& psw);
    bool checkNewPassword();
    bool checkSecondNewPassword();
    bool readCommand(const std::string& cmd);
    void exitATM();
    bool isAccountFormatValidInput(const std::string &s);
    int checkMainMenuCommand(const std::string &cmd);
    std::string getCurrentUserName();
    bool resetAllAccounts();
    bool isAccountLocked();  // 检查账户是否被锁定
    void lockAccount();      // 锁定账户
};

#endif // SERVER_HPP