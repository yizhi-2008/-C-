#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    vector<string> s;
    //vector<int> v;
    string a;
    int b;
    //int length;
    while(cin>>a){
        //length=a.size();
        s.push_back(a);
    }
    int n=s.size();
    vector<int> v(n*n);
    v[0]=n;
    int index=1;
    bool Switch = true;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            char ch=s[i][j];
            if(Switch){
                if(ch!='0'){
                    Switch=false;
                    index++;
                }
                v[index]++;
            }else{
                if(ch!='1'){
                    Switch=true;
                    index++;
                }
                v[index]++;
            }
        }
    }
    for(int i=0;i<=index;i++){
        cout<<v[i]<<" ";
    }
}