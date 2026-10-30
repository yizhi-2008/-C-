#include <iostream>
#include <vector>
#include <chrono>
#include <random>
using namespace std;

#include <iostream>
using namespace std;



random_device seed;
    seed_seq shuzi{seed(),seed(),seed(),seed()};
    mt19937 gen(shuzi);

int randomdevice(){
    uniform_int_distribution<int> shuziji(1,1000);
    int result=shuziji(gen);
    return result;
}
// 全局变量，用于在两次 read() 调用之间保留缓冲区的字符
char ch; 

// 快速读入一个整数（支持负号）
inline long long read() {
    int x = 0, f = 1; // x 存放结果，f 存放符号（默认正号）
    ch = getchar();   // 获取第一个字符
    
    // 1. 跳过非数字字符（空格、换行、负号等）
    while (ch < '0' || ch > '9') {
        if (ch == '-') f = -1; // 记录负号
        ch = getchar();
    }
    
    // 2. 读取数字字符并转换为整数
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + ch - '0'; // 核心：字符转数字并累加
        ch = getchar();        // 往后读一位
    }
    
    return x * f; // 乘上符号返回
}





int main(){
    // 1. 关闭 C 和 C++ 标准流的同步（极大提升 cin / cout 速度）
    //ios::sync_with_stdio(false);
    
    // 2. 解除 cin 和 cout 的绑定（减少无意义的刷新操作）
 //   cin.tie(nullptr); 
    // auto start=chrono::high_resolution_clock::now();
    int n;
    cin>>n;
    auto start=chrono::high_resolution_clock::now();
    vector<long long> SUM(2*n-1,0);
    //vector<vector<long long>> v(n,vector<long long>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            int x=randomdevice();
            //cin>>x;
            // v[i].push_back(n);
            SUM[i+j]+=read();
        }
    }
    for(int i=0;i<2*n-1;i++){
        cout<<SUM[i]<<"\n";
    }
    auto end=chrono::high_resolution_clock::now();
    double times=chrono::duration<double>(end-start).count();
    cout<<"时间："<<times<<endl;;
}