#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

// 计算数位和，参数使用 long long
int sum(long long n){
    int s = 0;
    while(n > 0){
        s += n % 10;
        n /= 10;
    }
    return s;
}

int main(){
    // 优化输入输出速度，防止大数据超时
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if(!(cin >> n)) return 0;

    for(int i = 0; i < n; i++){
        // 题目 l 和 r 达到了 10^18，必须用 long long
        long long l, r;
        cin >> l >> r;
        
        long long total_S = 0; // 结果用 long long 存
        
        for(long long j = l; j <= r; j++){
            // 特判：题目说 x >= 10 才可以拆分，以防万一
            if (j < 10) continue;

            vector<int> v;
            long long g = 10; // g 也要用 long long，防止越界
            
            // 修复了死循环：当切分点大于数字时，自动退出
            while(j / g > 0){
                long long left_part = j / g;
                long long right_part = j % g;
                
                v.push_back(abs(sum(left_part) - sum(right_part)));
                
                g *= 10; // 直接每次乘 10 即可，不需要 k 和 for 循环了
            }
            
            // 确保 v 不为空再取最小值
            if (!v.empty()) {
                sort(v.begin(), v.end());
                total_S += v[0];
            }
        }
        cout << total_S << "\n";
    }
    return 0;
}