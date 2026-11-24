// ============================================================
// spdlog 使用示例（header-only 模式：只用头文件，不需要链接 libspdlog）
//
// 编译：
//   g++ -std=c++17 -pthread -I third_party/spdlog/include notes/spdlog_demo.cpp -o notes/spdlog_demo
// 运行（在仓库根目录）：
//   ./notes/spdlog_demo
//
// spdlog 源码位置：third_party/spdlog（v1.17.0，来自 https://github.com/gabime/spdlog）
// ============================================================
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <filesystem>
#include <memory>
#include <vector>

int main() {
    std::filesystem::create_directories("logs");  // 日志统一写到 logs/

    // ---------- 1. 最简单的用法：默认 logger，直接打到控制台 ----------
    spdlog::info("你好，spdlog！");
    spdlog::info("支持 {} 风格的格式化：{} + {} = {}", "fmt", 1, 2, 1 + 2);
    spdlog::warn("这是警告");
    spdlog::error("这是错误");

    // ---------- 2. 同时输出到控制台和文件 ----------
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    console_sink->set_level(spdlog::level::debug);  // 控制台只显示 debug 及以上

    auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/app.log", true);
    file_sink->set_level(spdlog::level::trace);     // 文件里连 trace 都记

    std::vector<spdlog::sink_ptr> sinks{console_sink, file_sink};
    auto logger = std::make_shared<spdlog::logger>("multi", sinks.begin(), sinks.end());
    logger->set_level(spdlog::level::trace);        // logger 自身允许的最低级别
    // %Y-%m-%d %H:%M:%S.%e 时间，%n logger 名，%^%l%$ 带颜色的级别，%v 正文
    logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%n] [%^%l%$] %v");
    spdlog::register_logger(logger);                // 注册后可用 spdlog::get("multi")

    logger->trace("trace：只在文件里出现");
    logger->debug("debug：控制台和文件都有");
    logger->info("info：一条普通信息");

    // ---------- 3. 按大小滚动的日志文件 ----------
    // 单个文件最大 1 MB，最多保留 3 个历史文件（rotating.log + .1/.2/.3 共 4 个，总计约 4 MB）
    auto rotating = spdlog::rotating_logger_mt("rotating", "logs/rotating.log", 1024 * 1024, 3);
    for (int i = 0; i < 100; ++i) {
        rotating->info("第 {} 条滚动日志", i);
    }
    rotating->flush();  // 立即落盘，程序崩溃也不丢

    // ---------- 4. 全局日志级别 ----------
    spdlog::set_level(spdlog::level::warn);
    spdlog::info("这条 info 不会显示（被 warn 级别挡住）");
    spdlog::warn("这条 warn 会显示");
    spdlog::set_level(spdlog::level::info);  // 恢复

    // ---------- 5. 收尾 ----------
    spdlog::info("演示结束，日志文件在 logs/ 目录里。");
    spdlog::shutdown();  // 刷盘并释放所有 logger
    return 0;
}
