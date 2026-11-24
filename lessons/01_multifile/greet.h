#pragma once          // 防止同一个头文件被重复包含
#include <string>

// 只有声明，没有函数体。所有包含它的 .cpp 都知道这个函数的签名。
std::string greeting(const std::string& name);