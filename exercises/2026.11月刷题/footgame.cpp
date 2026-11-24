#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

struct player{
    int time;
    int number;
    int team;
    int redcard=0;
    bool operator<(const player& b)const{
        if(time!=b.time)return time<b.time;
        if(team!=b.team)return team<b.team;  //这里先重载了，就要求主队映射数字更小
        return number>b.number;
    }
};

int main(){
    string a,b;
    cin>>a>>b;
    unordered_map<int,player> host;//这里创建两个数组分别管理主队和客队
    unordered_map<int,player> guest;//我要快速找到对应编号的队员，管理他的信息，用map就刚好，因为不用排序


    int n;
    cin>>n;
    vector<player> redcard;
    int time1,number1;
    char team1,card;
    for(int i=0;i<n;i++){
        cin>>time1>>team1>>number1>>card;
        if(team1=='h'){
            host[number1].team=0;
            host[number1].number=number1;
            host[number1].time=time1;
            if(card=='y')host[number1].redcard+=1;
            else host[number1].redcard+=2;

            if(host[number1].redcard>=2)redcard.push_back(host[number1]);
        }else{
            guest[number1].team=1;
            guest[number1].number=number1;
            guest[number1].time=time1;
            if(card=='y')guest[number1].redcard+=1;
            else guest[number1].redcard+=2; 
            
            if(guest[number1].redcard>=2)redcard.push_back(guest[number1]);
        }
    }
    if(redcard.size()==0){cout<<"No Red Card";return 0;}

    sort(redcard.begin(),redcard.end());//sort默认的运算符是<，上面的重载运算符发挥了作用
    for(int i=0;i<redcard.size();i++){
        if(redcard[i].team==0)cout<<a<<" ";
        else cout<<b<<" ";
        cout<<redcard[i].number<<" ";
        cout<<redcard[i].time<<"\n";

    }
}