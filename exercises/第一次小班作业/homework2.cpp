#include <iostream>
#include <cmath>    // 必须包含此头文件才能使用 ceil
using namespace std;

int main() {
    double x;
    
    // 读取输入的实数
    if (cin >> x) {
        // 使用 ceil(x) 向上取整
        // 因为 ceil 返回的是 double 类型，所以强制转换为 long long 类型输出整数
        long long result = static_cast<long long>(ceil(x)); 
        cout << result << endl;
    }
    
    return 0;
}