# C++ 学习工程

Ubuntu (WSL) 下的 C++ 练习项目。

## 目录结构
- basics/     : 基础语法练习（变量、循环、判断、数组、结构体、随机数、排序等）
- algorithms/ : 数据结构与算法
- exercises/  : 每学一个主题的针对性练习
- notes/      : 学习笔记
- output/     : 编译产物 / 测试数据

## 编译与运行（Ubuntu / WSL）
在终端里：
    cd ~/C++/basics
    g++ -g -std=c++17 文件名.cpp -o 文件名
    ./文件名

或在 VSCode 中：`Ctrl+Alt+B` 编译，`F5` 调试。

## 学习路线
1. 基本功：函数、引用与指针、std::vector 与 STL
2. 面向对象：class、继承、多态、RAII、智能指针
3. 进阶：模板、lambda、异常、fstream
4. 数据结构与算法：复杂度、链表/栈/队列/哈希表/树/堆、排序/二分/DP/图
5. 工程习惯：git、调试器、编译警告 -Wall -Wextra

## 跨平台说明
需要 Windows 控制台 API 的地方统一用 `#ifdef _WIN32` 包裹，保证 Windows / Linux 都能编译。
