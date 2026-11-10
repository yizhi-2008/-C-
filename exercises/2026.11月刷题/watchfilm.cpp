// #include <cstido>

// int language[1001];
// int sat[20000],bassat[20000];

// namespace in{
//     char buf(1<<16);
//     int len=0,pos=0;
//     inline char getchar(){
//         if(pos==len){
//             len=fread(buf,1,size0f(buf),stdin);
//             pos=0;
//             if(len==0)return -1;
//             return buf[pos++];
//         }
//         return buf[pos++];
//     }

//     inline int nextint(){
//         char c=getchar();
//         while(c<=''){c=getchar();}
//         int x=c-'0';
//         c=getchar();
//         while(c>' '){
//             x=10*x+(c-'0');
//             c=getcar();
//         }
//         return x;
//     }
// }

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int n;
    cin>>n;
    vector<int> scilan(n);
    for(int i=0;i<n;i++){
        cin>>scilan[i];
    }
    int m;
    cin>>m;
    vector<int> audio(m);
    vector<int> caption(m);
    for(int i=0;i<m;i++){cin>>audio[i];}
    for(int i=0;i<m;i++){cin>>caption[i];}

    //处理完数据输入，接着是离散化，这里是针对语言种类很多的情况
    vector<int> language;
    language.reserve(n+2*m);
    language.insert(language.end(),scilan.begin(),scilan.end());
    language.insert(language.end(),audio.begin(),audio.end());
    language.insert(language.end(),caption.begin(),caption.end());

    sort(language.begin(),language.end());
    language.erase(unique(language.begin(),language.end()),language.end());

    vector<int> language1(language.size(),0);
    auto it=[&](int x){return (int)(lower_bound(language.begin(),language.end(),x)-language.begin());};
    for(int i=0;i<n;i++){
        language1[it(scilan[i])]++;//这里严重错误了，这里实在改语言种类了
    }

    pair<int,int> best={-1,-1};
    for(int i=0;i<m;i++){
        pair<int,int> cur={language1[it(audio[i])],language1[it(caption[i])]};
        if(cur>best)best=cur;
    }
    if(best.first==0&&best.second==0){cout<<"unsatisfied";return 0;}
    bool first=true;
    for(int i=0;i<m;i++){
        if(language1[it(audio[i])]==best.first&&language1[it(caption[i])]==best.second){
            if(!first)cout<<" ";
            first=false;
            cout<<i+1;
        }
    }
}