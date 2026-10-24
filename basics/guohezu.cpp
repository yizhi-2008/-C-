#include <iostream>
using namespace std;

void horse(int a,int b,bool hursectrl[][25]);
int count2(int a,int b,bool hursectrl[][25],long long count1[][25]);


int main(){
    int hx1,hy1,tx1,ty1;
    cin>>tx1>>ty1>>hx1>>hy1;
    bool hursectrl[25][25]={false};
    long long count1[25][25]={0};

    horse(hx1,hy1,hursectrl);
}

void horse(int a,int b;bool hursectrl[][25]){
    int dx[8]={-2,-1,1,2,2,1,-1,-2};
    int dy[8]={1,2,2,1,-1,-2,-2,-1};
    for(int i=0;i<8;i++){
        int x=a+dx[i];
        int y=b+dy[i];
        if(x>=0&&x<25&&y>=0&&y<25){
            hursectrl[x][y]=true;
        }
    }
    hursectrl[x][y]=true;
}

int count2(int a,int b,bool hursectrl[][25],count1[][25]){
    
}