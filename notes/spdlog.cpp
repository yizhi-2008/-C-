#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <iostream>
#include <vector>
#include <memory>//这里有只能指针
#include <filesystem>


int main(){
    std::filesystem::create_directories("logs");



    spdlog::info("你好，spdlog！");
    spdlog::info("支持 {} 风格的格式化：{} + {} = {}", "fmt", 1, 2, 1 + 2);
    spdlog::warn("这是警告");
    spdlog::error("这是错误");

    //下面是控制台和文件操作
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    console_sink->set_level(spdlog::level::debug);
    auto file_sink= std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/app.log",true);
    file_sink->set_level(spdlog::level::trace);
    
    std::vector<spdlog::sink_ptr> sinkd{console_sink,file_sink};
    auto logger=std::make_shared<spdlog::logger>("multi",sinkd.begin(),sinkd.end());
    logger->set_level(spdlog::level::trace);



    logger->set_pattern("[%Y-%m-%d %H:%M:%S] [%n] [%^%l%$] %v");
    spdlog::register_logger(logger);

    logger->trace("trace：只在文件里出现");
    logger->debug("debug：控制台和文件都有");
    logger->info("info：一条普通信息");


    //滚动

}