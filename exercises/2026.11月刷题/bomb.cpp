#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    int T;
    cin>>T;
    int m,n;
    for(int i=0;i<T;i++){
        cin>>n>>m;
        int SUM=0;
        vector<string> ss(n);
        for(int j=0;j<n;j++){
            cin>>ss[j];
        }
        vector<int> column(m);
        vector<int> row(n);
        for(int j=0;j<n;j++){
            for(int k=0;k<m;k++){
                if(ss[j][k]=='*')row[j]++;
            }
        }
        for(int j=0;j<m;j++){
            for(int k=0;k<n;k++){
                if(ss[k][j]=='*')column[j]++;
            }
        }
        for(int j=0;j<n;j++){
            for(int k=0;k<m;k++){
                if(ss[j][k]=='*')SUM++;
            }
        }
        bool out;
        bool t=true;
        for(int j=0;j<n&&t;j++){
            for(int k=0;k<m;k++){
                out=true;
                if(ss[j][k]=='*'){
                    if(SUM==row[j]+column[k]-1){cout<<"YES"<<"\n";out=false;t=false;break;}
                }else{
                    if(SUM==row[j]+column[k]){cout<<"YES"<<"\n";out=false;t=false;break;}
                }
            }
        }
        if(out){cout<<"NO"<<"\n";}
    }
}