#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
using namespace std;

vector<string> str(21);
char c;
int n;
vector<int> used(21);
vector<int> length;

//开始搜索
//先写一个返回值为string的merge
// string merge(const string& a,const string& b){
//     string re=b+"#"+a;
//     vector<int> pi(re.size(),0);
//     for(int i=1;i<(int)re.size();i++){
//         int j=pi[i-1];
//         while(j>0&&re[i]!=re[j])j=pi[j-1];
//         if(re[i]==re[j])j++;
//         pi[i]=j;
//     }

//     int t=pi.back();
//     if(t==0)return "0";
//     if(t==(int)a.size())return "0";
//     return a+b.substr(t);
// }
string merge(const string& a,const string& b){
    int M=min((int)a.size(),(int)b.size());//从最长开始搜，一直到最短的，这样最终得到的就是最短的重合
    int t=0;
    for(int i=M-1;i>=1;i--){
        if(a.compare(a.size()-i,i,b,0,i)==0)
            t=i;
    }
    if(t==0)return "0";//一个匹配的都没有
    return a+b.substr(t);
}

//然后是dfs
void dfs(string s){
    length.push_back((int)s.size());
    for(int i;i<n;i++){
        if(used[i]>=2)continue;
        string result=merge(s,str[i]);
        if(result=="0")continue;
       // cout<<result<<"\n";
        used[i]++;
        dfs(result);
        used[i]--;
    }
}

int main(){
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>str[i];
    }
    cin>>c;

    for(int i=0;i<n;i++){
        if(str[i][0]==c){
            used[i]++;
            dfs(str[i]);
            used[i]--;
        }
    }

    auto it=max_element(length.begin(),length.end());
    cout<<*it;
}


vector<int> merge(const string& a,const string& b){
    string re=a+"#"+b;
    int n=(int)re.size();
    vector<int> pi(n,0);
    for(int i=1;i<n;i++){
        int j=pi[i-1];
        while(j>0&&re[i]!=re[i])j=pi[j-1];
        if(re[i]==re[j])j++;
        pi[i]=j;
    }

    vector<int> length;
    for(int l=n-1;l>0;l=pi[l-1]){
        length.push_back(pi[l]);
    }
    return length;
}