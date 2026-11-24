#include <iostream>
using namespace std;
int totalCells(int n); //请补充完整的函数声明语句
int main() {
    int n = 0;
    cin >> n;
    int k=totalCells(n);
    cout <<k; //请补充完整的函数调用语句
    return 0;
}
//以下方框中请补充完整的函数定义
int a[114514]={0};
int totalCells(int n){
    if(n==1)return 1;
    if(n==2)return 2;
    if(n==3)return 4;
    if(n==4)return 7;
    if(n==5)return 13;
    if(n==6)return 24;
    if(a[n]!=0)return a[n];
    return a[n]=2*totalCells(n-1)-totalCells(n-3)+totalCells(n-4);
}

