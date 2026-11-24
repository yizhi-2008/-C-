#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

    // int gcd(int a,int b){
    //     if(a<b)swap(a,b);
    //     if(a%b==0)return b;
    //     int c=a%b;
    //     return bgcd(c,b);
    // }

int gcd(int a,int b){
    return b? gcd(b,a%b):a;
}
 
int main(){
    int N;
    cin>>N;
    string str;
    int a1,b1,a2,b2;
    for(int i=0;i<N;i++){
      int l1=2,r1=0,l2=0,r2=0;
      cin>>str;
      int n=(int)str.size();
      r1=n-1;
      for(int j=0;j<n;j++){
        if(str[j]=='('){r1=j-1;l2=j+1;}
        if(str[j]==')')r2=j-1;
    }
    if(l2==0&&r2==0){
        string a=str.substr(2,r1-l1+1);
        int length1=(int)a.size();
        a1=stoi(a);b1=pow(10,length1);
        int GCD1=gcd(a1,b1);
        a1/=GCD1;b1/=GCD1;
        cout<<a1<<"/"<<b1<<"\n";
    }else if(r1==1){
        string b=str.substr(l2,r2-l2+1);
        int length2=(int)b.size();
        a2=stoi(b);b2=pow(10,length2)-1;
        int GCD2=gcd(a2,b2);
        a2/=GCD2;b2/=GCD2;
        cout<<a2<<"/"<<b2<<"\n";
    }
    else{
        string a=str.substr(2,r1-l1+1);
        string b=str.substr(l2,r2-l2+1);
        int length1=(int)a.size();
        int length2=(int)b.size();
        a1=stoi(a);b1=pow(10,length1);
        a2=stoi(b);b2=pow(10,length2)-1;
        int GCD1=gcd(a1,b1);int GCD2=gcd(a2,b2);
        a1/=GCD1;b1/=GCD1;a2/=GCD2;b2/=GCD2;
        b2*=pow(10,length1);
        int a3=a1*b2+a2*b1;int b3=b1*b2;
        int GCD3=gcd(a3,b3);
        a3/=GCD3;b3/=GCD3;
        cout<<a3<<"/"<<b3<<"\n";
    }

    }
}