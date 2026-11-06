#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main(){
    string ss;
    cin>>ss;
    string yuan="aouie";
    int n = (int)ss.size();
    bool isvalid=true;
    for(int i=0;i<n-1;i++){
        if(yuan.find(ss[i])==string::npos&&ss[i]!='n'){
            if(yuan.find(ss[i+1])==string::npos){
                isvalid=false;
                break;
            }
            // if(yuan.find(ss[n-1])==string::npos&&ss[n-1]!='n'){
            //     isvalid=false;
            //     break;
            // }

        }
    }
    if(yuan.find(ss[n-1])==string::npos&&ss[n-1]!='n'){
                isvalid=false;
            }
    if(isvalid)cout<<"YES";
    else cout<<"NO";
}