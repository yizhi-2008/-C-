#include <iostream>
#include <string>
#include <cctype>
#include <vector>
using namespace std;

int main(){
    int T; // 题目第一行是 T 组数据
    cin >> T;
    vector<string> ss(T);
    for(int i = 0; i < T; i++){
        cin >> ss[i];
    }
    
    for(int i = 0; i < T; i++){
        bool safe = true;
        bool found = false;
        int site1 = 0, site2 = 0;
        int distance1 = 0, distance2 = 0;
        int j = 0, k;
        
        while(j < (int)ss[i].size()){  
            found = false; 
            // 1. 找第一个数字
            for(; j < (int)ss[i].size(); j++){
                if(isdigit((unsigned char)ss[i][j])){
                    distance1 = ss[i][j] - '0';
                    site1 = j;
                    found = true;
                    break;
                }
            }
            // 如果整个字符串都没有数字了，直接结束当前单词的检查
            if(!found) break; 

            // 2. 找第二个数字
            // 这里给 site2 一个默认的兜底值，防止只有一个数字时发生错误
            site2 = (int)ss[i].size(); 
            distance2 = 0; 
            found = false; // 重置 found 用来记录是否找到第二个数字

            for(k = site1 + 1; k < (int)ss[i].size(); k++){
                if(isdigit((unsigned char)ss[i][k])){
                    distance2 = ss[i][k] - '0';
                    site2 = k;
                    found = true;
                    break;
                }
            }
            
            // 3. 如果没找到第二个数字，说明后面没有机器人了，肯定安全，直接退出
            if(!found) break;

            // 4. 找到了第二个数字，判断两个区间是否重叠
            // 两个数字的间距是 site2 - site1 - 1
            if(distance1 + distance2 > site2 - site1 - 1){
                safe = false;
                break;
            }else{
                // 没重叠，把第二个数字作为下一轮比较的“第一个数字”
                j = k; 
            }
        }
        
        cout << (safe ? "safe" : "unsafe") << "\n";
    }
    return 0;
}