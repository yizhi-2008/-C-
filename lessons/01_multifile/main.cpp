// 第一个多文件程序：main.cpp 只负责流程，具体功能在 greet.cpp 里。
#include <iostream>
#include <string>
#include <vector>

#include "greet.h"   // 只包含声明，不包含实现

int main() {
    std::vector<std::string> names{"世界", "WSL", "C++"};
    for (const auto& n : names) {
        std::cout << greeting(n) << '\n';
    }
    return 0;
}