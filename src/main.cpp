#include <iostream>
#include "ATM.hpp"
#include "UI.hpp"

// 程序入口：直接在浏览器中打开ATM界面
int main() {
    UI ui;  // 创建 UI 对象
    ui.openBrowserInterface();  // 直接打开浏览器界面
    return 0;
}