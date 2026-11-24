#include <iostream>
#include <string>
using namespace std;

int main(){
    int T;
    cin>>T;

    int day;
    string route;
    for(int i=0;i<T;i++){
        cin>>day;
        cin>>route;
        int flight=0;
        int flight1=0;
        int n=(int)route.size();
        for(int j=0;j<n-1;j++){
            if(route[j]=='S'&&route[j+1]=='T')flight++;
            else if(route[j]=='T'&&route[j+1]=='S')flight1++;
        }
        if(flight>flight1){cout<<"YES"<<"\n";}
        else{cout<<"NO"<<"\n";}
    }
}