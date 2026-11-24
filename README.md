# C++ 学习工程

Ubuntu (WSL) 下的 C++ 练习项目。

## 目录结构
- basics/     : 基础语法练习（变量、循环、判断、数组、结构体、随机数、排序等）
- algorithms/ : 数据结构与算法
- exercises/  : 每学一个主题的针对性练习
- notes/      : 学习笔记
- output/     : 编译产物 / 测试数据
- third_party/spdlog : 内置的日志库 spdlog 源码（header-only，用法见「日志库 spdlog」）
- logs/       : 运行示例程序时生成的日志（程序自动创建，已被 .gitignore 忽略）

## 编译与运行（Ubuntu / WSL）
在终端里：
    cd ~/C++/basics
    g++ -g -std=c++17 文件名.cpp -o 文件名
    ./文件名

或在 VSCode 中：`Ctrl+Alt+B` 编译，`F5` 调试。

## 日志库 spdlog

仓库里已经内置了 **spdlog v1.17.0** 源码：`third_party/spdlog/`（来自 https://github.com/gabime/spdlog 的 v1.17.0 标签，已删除 .git，作为普通源码跟仓库一起走）。

使用 **header-only 模式**：不装系统包、不需要 sudo、不用 `-lspdlog`，只要编译时加两个参数：

- `-I /home/yizhi/C++/third_party/spdlog/include`：让编译器找到 spdlog 头文件
- `-pthread`：spdlog 内部用到多线程，Linux 下需要链接 pthread

最小例子：

```cpp
#include <spdlog/spdlog.h>

int main() {
    spdlog::info("hello {}", 42);   // 默认输出到控制台
}
```

编译运行：

    g++ -std=c++17 -pthread -I /home/yizhi/C++/third_party/spdlog/include hello.cpp -o hello
    ./hello

完整示例（控制台 + 文件 + 滚动日志 + 日志级别）在 `notes/spdlog_demo.cpp`：

    g++ -std=c++17 -pthread -I /home/yizhi/C++/third_party/spdlog/include notes/spdlog_demo.cpp -o notes/spdlog_demo
    ./notes/spdlog_demo

VSCode 里已经配好：`.vscode/tasks.json` 的编译任务带上了上面两个参数（直接 `Ctrl+Alt+B` 就行），
`c_cpp_properties.json` 的 IntelliSense 包含路径也加了（`#include <spdlog/spdlog.h>` 不会画红波浪线）。

注意：header-only 模式每次编译都要把 spdlog 一起编一遍，比平时多花 10 秒左右，属于正常现象。
将来如果嫌慢，可以改成预编译成静态库再链接（`third_party/spdlog/src/spdlog.cpp` + `-DSPDLOG_COMPILED_LIB`）。

## 学习路线
1. 基本功：函数、引用与指针、std::vector 与 STL
2. 面向对象：class、继承、多态、RAII、智能指针
3. 进阶：模板、lambda、异常、fstream
4. 数据结构与算法：复杂度、链表/栈/队列/哈希表/树/堆、排序/二分/DP/图
5. 工程习惯：git、调试器、编译警告 -Wall -Wextra

## 跨平台说明
需要 Windows 控制台 API 的地方统一用 `#ifdef _WIN32` 包裹，保证 Windows / Linux 都能编译。
