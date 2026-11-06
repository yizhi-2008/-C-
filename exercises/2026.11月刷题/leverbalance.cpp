#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

int main(){
    int T;
    cin>>T;
    vector<string> ss(T);
    for(int i=0;i<T;i++){
        cin>>ss[i];
    }


    for(int i=0;i<T;i++){

        int n=(int)ss[i].size();
        int pivot=(int)ss[i].find("^");
        vector<int> lengthL;
        vector<int> lengthR;
        vector<int> mL;
        vector<int> mR;
    
    //求左边的力的效果
    for(int j=0;j<pivot;j++){
        if(isdigit(static_cast<unsigned char>(ss[i][j]))){
            mL.push_back(ss[i][j]-'0');
            lengthL.push_back(pivot-j);
        }
    }
    
    //右边的力的效果
    for(int j=pivot+1;j<n;j++){
        if(isdigit(static_cast<unsigned char>(ss[i][j]))){
            mR.push_back(ss[i][j]-'0');
            lengthR.push_back(j-pivot);
        }
    }

    //求总和
    int SUML=0;
    int SUMR=0;
    for(int j=0;j<(int)mL.size();j++){
        SUML+=mL[j]*lengthL[j];
    }
    for(int j=0;j<(int)mR.size();j++){
        SUMR+=mR[j]*lengthR[j];
    }
    if(SUML==SUMR)cout<<"balance"<<"\n";
    else if(SUML>SUMR)cout<<"left"<<"\n";
    else cout<<"right"<<"\n";
    }
}