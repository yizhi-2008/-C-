#include <iostream>

using namespace std;

int main(){
    int n;
    cin>>n;
    int sum_number=0;
    int x;
    for(int i=0;i<n;i++){
        cin>>x;
        if(x%4==0||x%7==0){
            sum_number+=x;
        }
    }
    cout<<sum_number;
}