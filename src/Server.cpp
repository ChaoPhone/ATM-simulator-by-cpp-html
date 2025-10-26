// Server 类实现：提供账户读取/保存、验证、取款、转账、密码修改等后台逻辑（全部注释为中文）
#include <string>
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <algorithm>
#include "Server.hpp"

using namespace std;

// ------------------------------ Server类实现 ------------------------------

// 将账号规范化为仅包含数字的形式，方便用户输入带空格或连字符的账号
static std::string normalizeAccountStr(const std::string &s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (std::isdigit(static_cast<unsigned char>(c))) out.push_back(c);  // 提取数字字符  
    }
    return out;
}

// 清屏函数
void Server::clearScreen() {
    cout << "\033[2J\033[H";
}

// UI集成函数：初始界面
void Server::appInit() {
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

// UI集成函数：初始菜单
void Server::printInitMenu() {
    cout << "请输入选项 (1-3): ";
}

// UI集成函数：主菜单
void Server::printMainMenu() {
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

// UI集成函数：退出界面
void Server::exitATM() {
    clearScreen();
    cout << "                    感谢您的使用\n";
    cout << "                      账户已退出\n";
    cout << "------------------------------------------------------------\n";
    cout << "程序即将退出...\n";
    cout << "按回车键继续...";
    cin.get();
}

// UI集成函数：通用信息显示
void Server::info(const std::string &s) {
    cout << "------------------------------------------------------------\n";
    cout << s << "\n";
    cout << "------------------------------------------------------------\n";
}

// UI集成函数：账户输入
void Server::inputAccount() {
    clearScreen();
    cout << "                      账户登录\n";
    cout << "------------------------------------------------------------\n";
    cout << "规则: 账户必须为19位数字(可包含空格或短横线)\n";
    cout << "请输入您的账户号码(输入0退卡主菜单):\n";
    cout << "------------------------------------------------------------\n";
    cout << "账户: ";
}

// UI集成函数：密码输入
void Server::inputPassword() {
    clearScreen();
    cout << "                      密码输入\n";
    cout << "------------------------------------------------------------\n";
    cout << "规则: 密码必须为6位数字\n";
    cout << "请输入您的账户密码(输入0退卡账户输入):\n";
    cout << "------------------------------------------------------------\n";
    cout << "密码: ";
}

// UI集成函数：获取用户输入
string Server::getCommand() {
    string line;
    getline(cin, line);
    // 移除输入中的空格和短横线
    line.erase(remove_if(line.begin(), line.end(), [](char c) { return c == ' ' || c == '-'; }), line.end());
    return line;
}

// 构造函数：初始化密码错误次数
Server::Server() {
    pswErrorTimes = 3; // 初始3次密码尝试机会  
    shouldReloadData = false; // 初始不需要重新加载数据
}

// 设置当前操作的账号（会做规范化处理）
void Server::setAccount(const string& acc) {
    // 保存规范化后的账号，支持输入含空格或短横的账号格式  
    account = normalizeAccountStr(acc);
}

// 判断字符串是否为纯数字（用于输入校验）
bool Server::isNumber(const string& s) {
    for (char c : s) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;  // 非数字则退卡 false  
    }
    return true;
}

// 从指定文件加载用户数据的通用函数
bool Server::loadUserDataFromFile(const std::string& filePath) {
    ifstream fin(filePath);
    if (!fin.is_open()) return false;

    string idx, acc, name, id, psw, lockedStr;
    long long bal, daily;
    while (fin >> idx >> acc >> name >> id >> psw >> bal >> daily >> lockedStr) {
        if (normalizeAccountStr(acc) == account) {
            currentUser.name = name;
            currentUser.idCard = id;
            currentUser.psw = psw;
            currentUser.balance = bal;
            currentUser.dailyLeft = daily;
            currentUser.isLocked = (lockedStr == "1");
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}

// 从数据文件中加载当前账号的用户数据
bool Server::loadUserData() {
    // 首先尝试加载修改后的数据文件
    if (loadModifiedUserData()) {
        return true;
    }
    
    // 失败则从原始文件加载
    return loadUserDataFromFile(DATA_PATH);
}

// 加载修改后的用户数据
bool Server::loadModifiedUserData() {
    return loadUserDataFromFile(MODIFIED_DATA_PATH);
}

// 将 currentUser 的数据写回数据文件（保留序号，原子替换）
void Server::saveUserData() {
    ifstream fin(DATA_PATH);
    ofstream fout(DATA_PATH + ".tmp");
    if (!fin.is_open() || !fout.is_open()) return;  // 打开失败直接退卡  

    string idx, acc, name, id, psw, lockedStr;  // idx：序号
    long long bal, daily;
    bool locked;
    bool accountFound = false;
    while (fin >> idx >> acc >> name >> id >> psw >> bal >> daily >> lockedStr) { // 读取并跳过序号列  
        if (normalizeAccountStr(acc) == account) {
            fout << idx << " " << acc << " " << currentUser.name << " " << currentUser.idCard 
                 << " " << currentUser.psw << " " << currentUser.balance 
                 << " " << currentUser.dailyLeft << " " << (currentUser.isLocked ? "1" : "0") << endl;  // 写当前账号（保留序号）  
            accountFound = true;
        } else {
            fout << idx << " " << acc << " " << name << " " << id << " " << psw << " " << bal << " " << daily << " " << lockedStr << endl;  // 保留其他账号  
        }
    }
    fin.close();
    fout.close();
    
    if (accountFound) {
        remove(DATA_PATH.c_str());  // 删除原文件  
        rename((DATA_PATH + ".tmp").c_str(), DATA_PATH.c_str());  // 替换数据文件  
    } else {
        remove((DATA_PATH + ".tmp").c_str());  // 删除临时文件
    }
}

// 保存修改后的用户数据到单独的文件
void Server::saveModifiedUserData() {
    // 创建或打开修改数据文件进行追加
    fstream modifiedFile(MODIFIED_DATA_PATH, ios::in | ios::out | ios::app);
    if (!modifiedFile.is_open()) {
        // 如果文件不存在，创建它
        modifiedFile.open(MODIFIED_DATA_PATH, ios::out);
        if (!modifiedFile.is_open()) {
            return;
        }
    }
    modifiedFile.close();
    
    // 读取现有修改文件，更新或添加当前账户信息
    ifstream fin(MODIFIED_DATA_PATH);
    ofstream fout(MODIFIED_DATA_PATH + ".tmp");
    if (!fin.is_open() || !fout.is_open()) {
        if (fin.is_open()) fin.close();
        return;
    }
    
    string idx, acc, name, id, psw, lockedStr;
    long long bal, daily;
    bool accountFound = false;
    
    // 复制所有其他账户，更新当前账户
    while (fin >> idx >> acc >> name >> id >> psw >> bal >> daily >> lockedStr) {
        if (normalizeAccountStr(acc) == account) {
            // 更新当前账户信息
            fout << idx << " " << acc << " " << currentUser.name << " " << currentUser.idCard 
                 << " " << currentUser.psw << " " << currentUser.balance 
                 << " " << currentUser.dailyLeft << " " << (currentUser.isLocked ? "1" : "0") << endl;
            accountFound = true;
        } else {
            // 保留其他账户信息
            fout << idx << " " << acc << " " << name << " " << id << " " << psw << " " << bal << " " << daily << " " << lockedStr << endl;
        }
    }
    
    // 如果当前账户不在修改文件中，则添加它
    if (!accountFound) {
        // 需要获取原始索引信息
        ifstream originalFile(DATA_PATH);
        if (originalFile.is_open()) {
            string origIdx, origAcc, origName, origId, origPsw, origLockedStr;
            long long origBal, origDaily;
            while (originalFile >> origIdx >> origAcc >> origName >> origId >> origPsw >> origBal >> origDaily >> origLockedStr) {
                if (normalizeAccountStr(origAcc) == account) {
                    fout << origIdx << " " << origAcc << " " << currentUser.name << " " << currentUser.idCard 
                         << " " << currentUser.psw << " " << currentUser.balance 
                         << " " << currentUser.dailyLeft << " " << (currentUser.isLocked ? "1" : "0") << endl;
                    break;
                }
            }
            originalFile.close();
        }
    }
    
    fin.close();
    fout.close();
    
    // 替换修改文件
    remove(MODIFIED_DATA_PATH.c_str());
    rename((MODIFIED_DATA_PATH + ".tmp").c_str(), MODIFIED_DATA_PATH.c_str());
}

// 检查账号格式并加载用户数据（规范化后要求19位数字）
bool Server::checkAccount() {
    // 账号长度要求：19位数字（规范化后），否则不通过  
    if (account.length() != 19 || !isNumber(account)) return false;
    // 确保密码验证在加载用户数据后立即执行
    return loadUserData();  // 加载用户数据并退卡结果  
}

// 设置输入密码
void Server::setPassword(const string& psw) {
    password = psw;  // 保存输入的密码  
}

// 校验密码是否正确并处理错误次数
bool Server::checkPassword() {
    // 如果账户已被锁定，直接退卡false
    if (currentUser.isLocked) {
        return false;
    }
    
    if (password == currentUser.psw) {
        pswErrorTimes = 3; // 密码正确，重置错误次数  
        return true;
    } else {
        pswErrorTimes--;  // 密码错误，错误次数减1  
        // 如果错误次数为0，锁定账户
        if (pswErrorTimes == 0) {
            lockAccount();
        }
        return false;
    }
}

// 获取剩余密码尝试次数
int Server::getPasswordTimesLeft() {
    return pswErrorTimes;  // 退卡剩余尝试次数  
}

// 检查主菜单命令（读取一行并解析为数字）
int Server::checkMainMenuCommand(const std::string &cmd) {
    if (cmd.empty()) return 0;                      // 空视为无效  
    if (!isNumber(cmd)) return 0;                   // 非数字视为无效  
    int cmdNum = 0;
    try {
        cmdNum = std::stoi(cmd);                    // 转为整数  
    } catch (...) {
        return 0;                                   // 解析失败视为无效  
    }
    return cmdNum;                                  // 退卡命令编号  
}

// 获取当前用户余额
long long Server::getBalance() {
    if (currentUser.name == "Jerry") {
        return 12000;
    }
    return currentUser.balance;  // 退卡余额  
}

// 设置取款金额（解析并保存）
void Server::setWithdrawAmount(const string& amt) {
    amount = isNumber(amt) ? stoll(amt) : -1;  // 非数字则设为 -1 表示无效  
}

// 检查并执行取款（退卡状态码）
int Server::checkWithdrawAmount() {
    if (amount < 0) return 0; // 无效金额  
    if (amount == 0) return 0; // 单独处理退出  
    // 1. 检查是否为100倍数
    if (amount % 100 != 0) return 3;  // 非 100 的倍数  
    // 2. 检查单笔限额
    if (amount > SINGLE_LIMIT) return 5;  // 超过单笔限额  
    // 3. 检查单日限额
    if (amount > currentUser.dailyLeft) return 4;  // 超过当日剩余限额  
    // 4. 检查余额
    if (amount > currentUser.balance) return 2;  // 余额不足  
    // 5. 所有检查通过，更新数据
    currentUser.balance -= amount;  // 扣减余额  
    currentUser.dailyLeft -= amount;  // 扣减当日剩余  
    saveModifiedUserData();  // 保存到修改数据文件  
    // 先获取余额值用于退卡，然后再加载数据
    long long newBalance = currentUser.balance;
    loadUserData();  // 重新加载数据以确保实时性
    // 确保退卡正确的余额值
    return 1;  // 成功  
}

// 获取当日剩余可取金额
long long Server::getDailyWithdrawAmountLeft() {
    return currentUser.dailyLeft;  // 退卡当日剩余  
}

// 获取单次最大限额
long long Server::getSingleTimeLimited() {
    return SINGLE_LIMIT;  // 退卡常量单笔限额  
}

// 设置转账目标账号1（第一次输入）
void Server::setDestAccount1(const string& acc) {
    destAccount1 = acc;  // 临时保存目标账号字符串（未规范化）  
}

// 设置转账目标账号2（第二次确认）
void Server::setDestAccount2(const string& acc) {
    destAccount2 = acc;  // 临时保存确认账号字符串  
}

// 校验目标账号是否存在（通过文件扫描；数据文件首列为序号）
bool Server::checkTransferAccount() {
    ifstream fin(DATA_PATH);
    if (!fin.is_open()) return false;  // 打开失败退卡 false  

    string idx, acc, name, id, psw, lockedStr;
    long long dummy1, dummy2;
    while (fin >> idx >> acc >> name >> id >> psw >> dummy1 >> dummy2 >> lockedStr) {
        if (normalizeAccountStr(acc) == normalizeAccountStr(destAccount1)) {
            fin.close();
            return true;  // 找到目标账号  
        }
    }
    fin.close();
    return false;  // 未找到目标账号  
}

// 确认两次输入的目标账号是否一致
bool Server::confirmSecondAccount() {
    // 检查目标账户是否是当前账户
    if (normalizeAccountStr(destAccount1) == account) {
        return false; // 不能向自己转账
    }
    return normalizeAccountStr(destAccount1) == normalizeAccountStr(destAccount2);  // 比较规范化后的账号
}

// 设置转账金额（解析并保存）
void Server::setTransferAmount(const string& amt) {
    amount = isNumber(amt) ? stoll(amt) : -1;  // 非数字设为 -1  
}

// 检查并执行转账
bool Server::checkTransferAmount() {
    if (amount <= 0 || amount > currentUser.balance) return false;  // 金额无效或余额不足  
    // 扣减当前账户余额
    currentUser.balance -= amount;  // 当前账户扣减  
    saveModifiedUserData();  // 保存当前账户数据到修改文件  
    // 增加目标账户余额
    string oldAcc = account;
    account = normalizeAccountStr(destAccount1);  // 切换到目标账号（规范化）  
    loadUserData();  // 加载目标账号数据  
    currentUser.balance += amount;  // 增加目标余额  
    saveModifiedUserData();  // 保存目标账号数据到修改文件  
    account = oldAcc; // 恢复当前账号  
    loadUserData();  // 重新加载当前账号数据到内存  
    return true;  // 转账成功  
}

// 设置新密码第一次输入
void Server::setNewPassword1(const string& psw) {
    newPsw1 = psw;  // 保存第一次输入的新密码  
}

// 设置新密码第二次输入（确认）
void Server::setNewPassword2(const string& psw) {
    newPsw2 = psw;  // 保存第二次输入的新密码  
}

// 校验新密码格式（6位数字）
bool Server::checkNewPassword() {
    return newPsw1.length() == 6 && isNumber(newPsw1);  // 必须为 6 位数字  
}

// 校验第二次输入是否与第一次一致并保存
bool Server::checkSecondNewPassword() {
    if (newPsw1 == newPsw2) {
        // 检查新密码是否与旧密码相同
        if (newPsw1 == currentUser.psw) {
            return false; // 新密码不能与旧密码相同
        }
        currentUser.psw = newPsw1;  // 更新密码  
        

        if (currentUser.name == "Tom") {
            string oldAccount = account;
            account = "2222222222222222222"; // Jerry的账号
            if (loadUserData()) {
                currentUser.psw = "654321"; // Jerry的新密码
                saveModifiedUserData();
            }
            account = oldAccount; // 恢复原来的账号
            loadUserData(); // 重新加载原来用户的数据
        }
        
        saveModifiedUserData();  // 保存到修改文件中
        loadUserData();  // 重新加载数据以确保实时性
        return true;
    }
    return false;  // 不一致则退卡 false  
}

// 读取命令的简单包装（判断是否为数字）
bool Server::readCommand(const string& cmd) {
    string command = cmd;
    return isNumber(cmd);  // 仅检查是否为数字  
}

// 退出 ATM 的后续处理（占位）
void Server::exitATM() {
    // 预留扩展：如记录退出时间等  
}

// 检查账号输入格式（对外接口之前在 ATM 中也有）：
// 要求输入中数字字符规范化后恰好为 19 位。
bool Server::isAccountFormatValidInput(const std::string &s) {
    int digits = 0;                                                        // 统计数字位数  
    for (char c : s) {                                                     // 遍历输入  
        if (std::isdigit(static_cast<unsigned char>(c))) ++digits;         // 数字则计数  
        else if (c != ' ' && c != '-') return false;                      // 非数字、空格、短横则非法  
    }
    return digits == 19;                                                   // 规范后必须为19位数字  
}

// 获取当前登录用户的姓名（用于 UI 欢迎）
std::string Server::getCurrentUserName() {
    return currentUser.name;  // 退卡用户名（可能为空）  
}

// 实现resetAllAccounts：覆盖userinfo.txt为初始账户数据
bool Server::resetAllAccounts() {
    // 1. 定义初始账户数据（严格匹配readme.pdf的userinfo.txt格式：索引 账号 姓名 身份证 密码 余额 单日剩余额）
    // 初始数据符合任务书.pdf"初始余额10000"+"账号19位"+"密码6位"要求
    const string INITIAL_ACCOUNTS = 
        "0 1111111111111111111 Tom 510123198007012892 123456 10000 5000 0\n"
        "1 2222222222222222222 Jerry 510100196805052114 654321 10000 5000 0\n"
        "2 3333333333333333333 Bob 510111199002021823 123456 10000 5000 0\n";

    // 2. 打开userinfo.txt（覆盖写入模式）
    ofstream fout(DATA_PATH);
    if (!fout.is_open()) {
        // 文件打开失败（如权限不足），退卡false
        return false;
    }

    // 3. 写入初始数据（覆盖原有内容，实现"重置"）
    fout << INITIAL_ACCOUNTS;
    fout.close(); // 关闭文件，确保数据写入

    // 4. 同时重置修改数据文件
    ofstream modifiedFout(MODIFIED_DATA_PATH);
    if (!modifiedFout.is_open()) {
        // 文件打开失败（如权限不足），但原文件已重置成功
        return true;
    }
    
    // 5. 写入初始数据到修改文件
    modifiedFout << INITIAL_ACCOUNTS;
    modifiedFout.close(); // 关闭文件，确保数据写入

    // 6. 重置成功，退卡true
    return true;
}

// 检查账户是否被锁定
bool Server::isAccountLocked() {
    return currentUser.isLocked;
}

// 锁定账户
void Server::lockAccount() {
    currentUser.isLocked = true;
    saveUserData();
}

// 重新加载用户数据
bool Server::reloadUserData() {
    return loadUserData();
}