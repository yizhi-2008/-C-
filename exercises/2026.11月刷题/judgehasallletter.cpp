#include <iostream>
#include <cctype>
#include <algorithm>
#include <string>
#include <unordered_set>
using namespace std;

int main(){
    int T;
    cin>>T;
    cin.ignore(10000,'\n');
    string letters="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string aa;


    for(int i=0;i<T;i++){
        getline(cin,aa);    
        transform(aa.begin(),aa.end(),aa.begin(),[](unsigned char c){return toupper(c);});
        int n=(int)aa.size();
        unordered_set<char> ch;
        for(int j=0;j<n;j++){
            if(isalpha(aa[j]))ch.insert(aa[j]);
        }


        if(ch.size()==26){cout<<"Yes";}
        else{
            cout<<"No"<<" ";
            for(int j=0;j<26;j++){
                if(ch.insert(letters[j]).second){
                    cout<<letters[j]<<" ";
                }
            }
        }
        cout<<"\n";
      //  ch.clear();
    }
}