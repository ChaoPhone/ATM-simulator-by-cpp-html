#ifndef ATM_HPP
#define ATM_HPP
#include <string>
#include "Server.hpp"
#include "UI.hpp"

// ATM核心类：整合Server和UI，控制程序流程
class ATM {
public:
    ATM(); // 构造函数
    
private:
    Server server;
    UI ui;
    std::string command; // 存储当前用户输入的命令
    bool shouldExitToInit; // 标志位，指示是否应该退出到初始界面

public:
    void run(); // 程序主循环
    void mainMenu(); // 主菜单流程
    void balance(); // 余额查询流程
    void withdraw(); // 取款流程
    void transfer(); // 转账流程
    void changePassword(); // 改密流程
    void exitATM(); // 退出流程
    void ExitToInitMenu(); // 退出到初始菜单
};

#endif