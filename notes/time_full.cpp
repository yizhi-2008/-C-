// notes/time.cpp
//
// 演示 C++20 的四个特性如何配合：
//   std::format          —— 把变量拼成人类可读的错误消息
//   std::chrono          —— 记录错误发生时的墙上时间
//   std::source_location —— 记录错误发生的文件、行号、函数
//   std::exception       —— 把上面三样东西装进一个异常对象，沿调用栈传播
//
// 编译：g++ -std=c++20 -Wall -Wextra -g notes/time.cpp -o notes/time
// 运行：./notes/time
//
// 要求：GCC >= 13（std::format 与 chrono 格式化），本机为 GCC 15.2。

#include <chrono>
#include <exception>
#include <format>
#include <iostream>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>

namespace {

// 返回当前本地时间，例如 "2026-11-20 19:48:47.089 CST"。
//
// system_clock 是“墙上时钟”，用来回答“事情发生在几点”；
// 如果要测量“过了多久”，应该用 steady_clock（单调，不受校时影响）。
std::string now_string() {
    using namespace std::chrono;

    // 固定成毫秒精度，std::format 的 %S 就会带 3 位小数。
    const auto now = floor<milliseconds>(system_clock::now());

    try {
        // zoned_time 把 UTC 时间点转换到本地时区；
        // %F = YYYY-MM-DD，%T = HH:MM:SS.fff，%Z = 时区缩写。
        return std::format("{:%F %T %Z}", zoned_time{current_zone(), now});
    } catch (const std::exception&) {
        // 精简系统可能没有 tzdata，current_zone() 会抛异常，退化为 UTC。
        return std::format("{:%F %T} UTC", now);
    }
}

}  // namespace

// 自定义异常：错误消息 + 抛出地点 + 抛出时间。
class AppError : public std::exception {
public:
    // loc 的默认实参在“调用点”求值：
    // 写 throw AppError{"..."} 时，loc 就是那条 throw 语句的位置。
    explicit AppError(std::string message,
                      std::source_location loc = std::source_location::current())
        : loc_(loc),
          when_(now_string()),
          what_(std::format("[{}] {}:{} in {}: {}",
                            when_, loc.file_name(), loc.line(),
                            loc.function_name(), message)) {}

    ~AppError() override = default;

    // what() 的契约：
    //   1. 返回的指针在异常对象存活期间一直有效；
    //   2. 函数本身 noexcept，不能抛异常。
    // 所以消息必须在构造时拼好存进 std::string，不能在这里临时 format。
    const char* what() const noexcept override { return what_.c_str(); }

    const std::source_location& where() const noexcept { return loc_; }
    const std::string& when() const noexcept { return when_; }

private:
    // 成员声明顺序要和初始化列表一致，避免 -Wreorder。
    std::source_location loc_;
    std::string when_;
    std::string what_;
};

// 子类演示：异常也可以有层次，catch (const AppError&) 能接住 ConfigError。
class ConfigError : public AppError {
public:
    explicit ConfigError(std::string message,
                         std::source_location loc = std::source_location::current())
        : AppError(std::move(message), loc) {}  // 把调用点的 loc 原样转发
};

// ---------- 演示 1：直接抛出并捕获 ----------
double divide(double a, double b) {
    if (b == 0.0) {
        // std::format 在编译期检查占位符和参数类型，写错会直接编译失败。
        throw AppError{std::format("除数不能为 0（a={}, b={}）", a, b)};
    }
    return a / b;
}

// ---------- 演示 2：跨函数传播 ----------
void load_config() {
    throw ConfigError{"找不到配置文件 config.ini"};
}

void init_app() {
    load_config();  // 中间层不捕获、不重新包装，原异常原样向上传播
}

int main() {
    std::cout << "===== 演示 1：直接抛出 =====\n";
    try {
        std::cout << "10 / 2 = " << divide(10, 2) << '\n';
        const double r = divide(1, 0);  // 这里抛出，下一行不会执行
        std::cout << "1 / 0  = " << r << '\n';
    } catch (const AppError& e) {
        std::cout << "what(): " << e.what() << '\n';
        std::cout << "文件  : " << e.where().file_name() << '\n';
        std::cout << "行号  : " << e.where().line() << '\n';
        std::cout << "函数  : " << e.where().function_name() << '\n';
        std::cout << "时间  : " << e.when() << '\n';
    }

    std::cout << "\n===== 演示 2：跨函数传播，位置仍是抛出点 =====\n";
    try {
        init_app();
    } catch (const std::exception& e) {  // 按基类引用捕获，多态生效
        std::cout << e.what() << '\n';
        if (const auto* p = dynamic_cast<const AppError*>(&e)) {
            std::cout << "（基类引用仍可还原为 AppError，抛出函数是 "
                      << p->where().function_name() << "）\n";
        }
    }

    std::cout << "\n===== 演示 3：format 的常用格式 =====\n";
    std::cout << std::format("π ≈ {:.3f}\n", 3.1415926);
    std::cout << std::format("{:>8}|{:<8}|\n", "right", "left");
    std::cout << std::format("{:#x} {:#b}\n", 255, 5);

    // 格式串在运行期才拿到时，std::format 不能直接用（它要求编译期常量），
    // 要用 std::vformat + std::make_format_args。
    int a = 1, b = 2;
    int sum = a + b;
    std::string_view pattern = "{} + {} == {}";
    std::cout << std::vformat(pattern, std::make_format_args(a, b, sum)) << '\n';
}