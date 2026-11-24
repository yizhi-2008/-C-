#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int l, m;
    cin >> l >> m;
    int left, right;
    
    // 1. 数组开到 l+2，防止 right+1 越界
    vector<int> v(l + 2, 0); 
    
    for(int i = 0; i < m; i++){
        cin >> left >> right;
        v[left]++;
        v[right + 1]--; // 差分标记
    }
    
    // 2. 统一在循环外部做前缀和
    for(int j = 1; j <= l + 1; j++){
        v[j] += v[j-1];
    }
    
    // 3. 只统计 [0, l] 范围内为 0 的个数
    // count(v.begin(), v.begin() + l + 1, 0) 也可以
    int ans = 0;
    for(int j = 0; j <= l; j++){
        if(v[j] == 0) ans++;
    }
    
    cout << ans << endl;
    return 0;
}