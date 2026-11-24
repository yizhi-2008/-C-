#include <iostream>
#include <cctype>
#include <algorithm>
#include <vector>
#include <stdexcept>
#include <string>
using namespace std;

class superint{
    private:
    vector<int> num;
    bool neg=false;

    static superint absadd(const superint& a,const superint& b);
    static superint abssub(const superint& a,const superint& b);
    static superint mulsmall(const superint& a,long long b);
    static superint absmul(const superint& a,const superint& b);
    static void absdivmod(const superint& a,const superint& b,superint& q,superint& s);
    int abscmp(const superint& b);
    void trim();

    public:
    superint():neg(false){};

    superint(long long n);
    explicit superint(const string& s);

    int compare(const superint& a,const superint& b);

    friend superint operator+(const superint& a,const superint& b);
    friend superint operator-(const superint& a,const superint& b);
    friend superint operator*(const superint& a,const superint& b);
    friend superint operator/(const superint& a,const superint& b);
    friend superint operator%(const superint& a,const superint& b);
    superint& operator+=(const superint& b);
    superint& operator-=(const superint& b);
    superint& operator*=(const superint& b);
    superint& operator/=(const superint& b);

    bool iszero()const{
        return this->num.empty();
    }

    size_t countsize()const{
        return this->num.empty()? 1:this->num.size();
    }

    string str()const;

     
};


superint::superint(long long n){
    superint result;
    result.neg=(n<0);
unsigned long long b=n<0? -(unsigned long long)n:(unsigned long long)n;
    while(b>0){
        result.num.push_back(b%10);
        b/=10;
    }
}


superint::superint(const string& a){
    int begin=0;
    int end=(int)a.size()-1;
    while(isspace(a[begin])&&begin<end){
        begin++;
    }
    while(isspace(a[end])&&end>begin){
        end--;
    }
    if(a[begin]=='-'||a[begin]=='+'){
        begin++;
        neg=a[begin]=='-'? true:false;
    }
    if(begin==end){
        throw invalid_argument("字符串没有数字，错误");
    }

    auto it=a.rbegin();
    while(it!=a.rend()){
        if(!isdigit(*it)){
            throw invalid_argument("非数字字符，错误");
        }
        num.push_back(*it-'0');
        it++;
    }
    this->trim();

}

void superint::trim(){
    while(!num.empty()&&num.back()==0){
        num.pop_back();
    }
}

string superint::str()const{
    if(num.empty()){
        return "0";
    }

    string result="";
    auto it=num.rbegin();
    while(it!=num.rend()){
        result+=static_cast<char>(*it+'0');
        it++;
    }

    return result;
}

int superint::abscmp(const superint& b){

}