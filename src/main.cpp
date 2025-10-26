#include <iostream>
#include "ATM.hpp"

// 程序入口：直接在浏览器中打开ATM界面
int main() {
    // 根据操作系统打开浏览器
#if defined(_WIN32) || defined(_WIN64)
    system("start \"\" \"data\\atm_ui.html\"");
#elif defined(__APPLE__)
    system("open data/atm_ui.html");
#else
    system("xdg-open data/atm_ui.html &");
#endif
    return 0;
}