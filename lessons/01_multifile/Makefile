# 变量：把重复出现的东西收拢到一处
CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -g
TARGET   := demo

# $(wildcard *.cpp) 自动找出当前目录所有源文件；
# $(SRCS:.cpp=.o) 把每个 a.cpp 变成 a.o
SRCS := $(wildcard *.cpp)
OBJS := $(SRCS:.cpp=.o)

# .PHONY 表示这些是“动作”而不是文件名，避免和同名文件冲突
.PHONY: all run clean

all: $(TARGET)

# 链接：把 .o 合成可执行文件。$@ 是目标名，$^ 是所有依赖
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# 编译：每个 .o 依赖自己的 .cpp，以及 greet.h
# 这里把 greet.h 写成所有 .o 的共同依赖，是手动版的“头文件依赖跟踪”：
# 改了 greet.h，两个 .o 都会重新编译。CMake 能自动算出这张图。
%.o: %.cpp greet.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)