#include <iostream>
#include <cctype>
#include <vector>
#include <string>
using namespace std;

vector<string> s;
int count1=0;

bool isvalid(char c){
    return isalnum(c)||c=='_';
}

void Count(const string& str,size_t l){
    if(l==string::npos)return;
    size_t a=str.find("@",l);if(a==string::npos)return;
    size_t b=str.find(".",a);if(b==string::npos)return;
    if(a+1==b){
        Count(str,b);
        return;
    }
    for(int i=(int)a+1;i<b;i++){
        if(!isalnum(str[i])){Count(str,b);return;}
    }
    
    // ❌ 错误 4：截断逻辑误伤后面的合法 @
    // 假设是 "a@b@c.com"，第一个 @ 和 . 之间有 @，你直接把起点跳到了 b（.的位置）
    // 这会导致 "b@c.com" 这个完全合法的邮箱被直接漏掉！
    for(size_t i=a+1;i<b;i++){
        if(str[i]=='@'||str[i]=='_'){
            Count(str,b); // 应该改成 Count(str, a + 1);
            return;
        }
    }
    
    // ❌ 错误 5：省去了中缀，破坏了字符串的连续性
    // 真实邮箱子串可以有 "a@t.com", "a@te.com" 等，
    // 如果你不把中间的 test 拼进去，main 里就无法正确计算后缀长度。
    string ss="@"; 
    
    // ❌ 错误 3：极其危险的 size_t 下溢崩溃
    // 如果输入是 "@abc.com"，a=0，0-1 会变成 18446744073709551615，直接越界崩溃！
    size_t ls=a-1;
    size_t rs=b+1;
    
    // ❌ 错误 2：while(ls > l) 漏掉了字符串开头的第一个字符
    // 当 ls 减到和 l 相等时，循环结束，导致索引为 0 的字符永远进不来。
    while(ls>l){
        if(isvalid(str[ls])){ss=str[ls]+ss;ls--;}
        else break;
    }
    while(rs<str.size()){
        if(isalpha(str[rs])){ss=ss+str[rs];rs++;}
        else break;
    }
    s.push_back(ss);
    Count(str,b);
}

int main(){
    string str;
    cin>>str;
    size_t l=0;
    Count(str,l);
    int n=(int)s.size();
    int llength;
    int rlength;
    for(int i=0;i<n;i++){
        int Size=(int)s[i].size();
        int indexa=(int)s[i].find("@");
        llength=indexa;
        
        // ❌ 错误 5 延续：因为你省去了中缀，这里的 rlength 算出来其实是中缀+后缀混合的长度，逻辑全乱了。
        rlength=Size-indexa-1; 
        
        // ❌ 错误 1：llength 的减法逻辑错误
        // 如果左边是 "1a2b"，遇到 'a' 就 break，llength 扣掉 '1' 算成 3。
        // 但实际上合法的起点只有 "a2b" 和 "b"（2种），因为数字不能当起点。
        for(int j=0;j<indexa;j++){
            if(isalpha(s[i][j]))break; 
            else{
                llength--; 
            }
        }
        llength=llength<0? 0:llength;
        count1+=llength*rlength;
    }
    cout<<count1;
}