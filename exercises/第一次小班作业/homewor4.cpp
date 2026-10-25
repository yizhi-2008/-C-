#include <iostream>
using namespace std;

int main() {
    long long x, y;
    
    if (cin >> x >> y) {
        // 1. 异或操作，不同的位变成 1
        long long diff = x ^ y;
        
        int distance = 0;
        
        // 2. 使用 & 1 和右移逐位检查
        while (diff > 0) {
            // 如果最低位是 1，计数器加 1
            distance += (diff & 1); 
            
            // 将数字右移一位，把刚才检查过的最低位丢掉
            diff >>= 1; 
        }
        
        cout << distance << endl;
    }
    
    return 0;
}