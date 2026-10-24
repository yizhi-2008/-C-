#include <iostream>
using namespace std;

class client{
    string name;
    string account;
    double overplus;
    double rate=0.1125;
public:
    client(string a,string b,double c):name(a),account(b),overplus(c){

    }
    void deposit(double a){
        overplus+=a;
    }
    virtual void withdraw(double a){
        if(overplus>=a){
            overplus-=a;
        }
        // if(overplus<a&&a-overplus<=1000000){
        //     overplus-=a;
        }
        else{
            cout<<"余额不足"<<endl;
        }
    }
    void show(){
        cout<<"姓名:"<<name<<endl;
        cout<<"账号:"<<account<<endl;
        cout<<"余额:"<<overplus<<endl;
        if(overplus<0){
            cout<<"透支额度:"<<endl;
        }
    }
    void showdebt(double rate){
        if(overplus<0){
            double debt =(-overplus)*rate;
            cout<<"透支额度:"<<debt<<endl;              
        }
    }
    // void reviserate(double a){
    //     rate=a;
}

class clientbrass:public client{
    public:
    void reviserate(double a){
        rate=a;
    }
    virtual void withdraw(double a){
        if(overplus>=a){
            overplus-=a;
        }
        else if(overplus<a&&a-overplus<=1000000){
            overplus-=a;
        }
        else{
            cout<<"余额不足"<<endl;

    }
}