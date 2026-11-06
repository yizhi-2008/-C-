#include <iostream>
using namespace std;

int main(){
    char ch[201];
    cin>>ch;
    char* p=ch,*q=ch;
    while(*q)q++;
    //此时q指向的是\0，其ASCLL码是0
    q--;
    while(p<q){
        swap(*p,*q);
        p++;
        q--;
    }
}