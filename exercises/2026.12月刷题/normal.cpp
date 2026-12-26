#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int k;
    cin>>k;

    double n,u,o;
    for(int i=0;i<k;i++){
        cin>>u>>o>>n;
        double res=(n-u)/o;
        //cout<<res;
        int row=res/0.1+1;
        int col=(res-0.1*(row-1))/0.01;
        cout<<row<<" "<<col+1<<endl;
    }

}