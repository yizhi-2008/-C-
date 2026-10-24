#include <iostream>
using namespace std;

int main() {
    long long n, x, y;
    
    // 读取输入的 n, x, y
    if (cin >> n >> x >> y) {
        // 特判：如果 x 为 0，防止除以 0 的错误（虽然题目一般保证 x>0）
        if (x == 0) {
            cout << n << endl;
            return 0;
        }

        // 计算虫子破坏的苹果数（向上取整）
        // 使用 (y + x - 1) / x 可以完美实现整数的向上取整
        long long eaten = (y + x - 1) / x; 

        // 剩下的完整苹果数
        long long remaining = n - eaten;

        // 如果虫子吃掉的比总数还多，剩余的不能是负数，最多为 0
        if (remaining < 0) {
            remaining = 0;
        }

        cout << remaining << endl;
    }
    
    return 0;
}