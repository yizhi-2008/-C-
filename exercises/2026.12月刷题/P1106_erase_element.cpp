#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;

string n;
int k;

class superint{
    public:
    vector<int> v;
    public:
    superint(){}
    superint(const string& a){
        for(auto it=a.begin();it!=a.end();it++){
            v.push_back(*it-'0');
        }
    }

    string str(){
        string result="";
        for(auto it=v.begin();it!=v.end();it++){
            result+=static_cast<char>(*it+'0');
        }
        return result;
    }

    // void Mysort(){
    //     sort(v.begin(),v.end());
    // }
    // void Myresize(int res){
    //     v.resize(res);
    // }
    void trim(){
        while(v.front()==0&&!v.empty()){
            v.erase(v.begin());
        }
    }
    bool isempty(){
        return v.empty();
    }
    //从左往右，跳过零去删
    //如果没有零，找到前k位里最小的值，轮着删
    void change(){
        int i=0;
        while(k>0){
            auto it=min_element(v.begin()+i,v.begin()+i+k+1);
            int era=distance(v.begin()+i,it);
            k-=era;
            v.erase(v.begin()+i,it);
            i++;
        }
    }
    
};



int main(){
    cin>>n>>k;
    int len=(int)n.size();
    int res=len-k;
    superint A(n);
    // auto it=min_element(A.v.begin(),A.v.begin()+k);
    // int tmp=distance(A.v.begin(),it);
    // A.v.erase(A.v.begin(),it);
    // cout<<*it<<"\n";
    // cout<<tmp<<"\n";
    // cout<<A.str();


    
    A.change();
    A.trim();
    if(A.isempty()){
      cout<<0;
       return 0;
    }
    cout<<A.str();
    
}