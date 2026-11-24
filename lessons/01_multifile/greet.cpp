#include "greet.h"

#include <string>

// 这里是唯一的实现。改名、改行为，只需要改这一个文件。
std::string greeting(const std::string& name) {
    return "你好, " + name + "!";
}