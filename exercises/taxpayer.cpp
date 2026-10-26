#include <iostream>
using namespace std;

int main(){
    int income,minus;
    cin>>income>>minus;
    int taxbase=income-minus-5000;
    double tax;
    if(taxbase<=0){tax=0;}
    else if(taxbase<=3000){tax=taxbase*0.03;}
    else if(taxbase<=12000){tax=taxbase*0.1-210;}
    else if(taxbase<=25000){tax=taxbase*0.2-1410;}
    else if(taxbase<=35000){tax=taxbase*0.25-2660;}
    else if(taxbase<=55000){tax=taxbase*0.3-4410;}
    else if(taxbase<=80000){tax=taxbase*0.35-7160;}
    else{tax=taxbase*0.45-15160;}
    cout<<tax;
}