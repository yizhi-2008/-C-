#include <iostream>
#include <algorithm>
#include <vector>
#include <unordered_map>
using namespace std;

struct films{
    int caption;
    int audio;
};

void findmostfrequency(vector<int>& v,int& cur_size);

int max_frequency=0;//可能不会有出现最大频率的语言种类，诶！！，还是要的，我要有一个向下配对的起点
unordered_map<int,int> countmax;

int main(){
    int n;
    cin>>n;
    vector<int> scilanguage(n);
    for(int i=0;i<n;i++){
        cin>>scilanguage[i];
        countmax[scilanguage[i]]++;
        max_frequency=countmax[scilanguage[i]]>max_frequency? countmax[scilanguage[i]]:max_frequency;
    }

                    //这些才是真正不需要的东西//
    vector<int> most_frequency_of_language;
    int cur_size=(int)most_frequency_of_language.size();//现在是零，正好是遍历的起点
    int now_size=cur_size;


    int Max_frequency=max_frequency;




    int m;
    cin>>m;
    vector<films>  film(m+1);
    for(int i=1;i<=m;i++){
        cin>>film[i].audio;//这是满意
    }
    for(int i=1;i<=m;i++){
        cin>>film[i].caption;//这是基本满意
    }

    //先把satisfied找出来
    vector<int> satisfied;
    vector<int> basicallysatisfied;

    bool continuation=true;//就像上面考虑的，如果出现频率最多的语言没有对应的音频，就要向下配对，优先级毕竟就在这里
    while(continuation){
        int i=1;
        findmostfrequency(most_frequency_of_language,cur_size);


        for(int k=now_size;k<cur_size;k++){  //遍历新加入的元素，只有当上一个电影音频语言，在电影音频里面没有查到才会进行，也就是cur_size==noe_size
        if(film[i].audio==most_frequency_of_language[k]){
            satisfied.push_back(i);
            i++;   //这里应该就把现在的最大出现频率的语言的音频电影导入了
        }
        }
        if(satisfied.empty()){
            max_frequency--;//没找到对应语言的电影的音频
            now_size=cur_size;//跳过这些电影，虽然我想直接clear这个vector的，然后用for+：遍历，但是我还是喜欢这样的指针
        }else{
            continuation=false;   //找到了就不继续了
        }
    }
    if(cur_size==0){cout<<"unsatisfied";return 0}
    if(cur_size==1){
        cout<<satisfied[0];
    }
    else{
        //从这些satisfied的里面开始找基本满意的数量了，unordered_map里面还有原始数据，但是max_frequency已经没了,我用大写Max来储存吧
        //写到这里已经是屎山代码了，现在从satisfied里面取来比较basicallysatisfied
        for(auto Film:satisfied){
            if(film[Film].caption==)
        }

    }


}
void findmostfrequency(vector<int>& most_frequency_of_language,int& cur_size){

    for(auto const& pair:countmax){
        if(pair.second==max_frequency){
            most_frequency_of_language.push_back(pair.first);
            cur_size++;
        }
    }    
    int N=(int)most_frequency_of_language.size();  
}