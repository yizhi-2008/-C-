#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <stdexcept>
#include <algorithm>
using namespace std;

class superint{
    public:
    //先是构造函数
    superint():neg(false){};//默认构造函数，vector默认值是零，零没有符号
    superint(long long value);//提供普通数和高精度数的隐式转换
    explicit superint(const string& text);//这里是高精度数实现的主场.//explicit你知道的啊，字符转数字，数字再隐式转换，这里几乎就构建错了数字
    string str()const;//const声明不修改，返回值是一个string，这是输出的前置函数，把vector<int>转换成string，再带上正负号


    bool iszero()const{return num.empty();}//判断是零，因为零是没有符号的，这里也确定了空数组是零
    bool isneg(){return neg;}

    size_t digitCount()const{
        return num.empty()? 1:num.size();
    }//返回值可以用来作绝对值比较的第一层防线

    superint abs(){
        superint result=*this;
        result.neg=false;
        return result;
    }//得到一个数的绝对值，是配合打印函数来用的

    int compare(const superint& b)const;

    //符合运算符
    superint& operator+=(const superint& b);
    superint& operator-=(const superint& b);
    superint& operator*=(const superint& b);
    superint& operator/=(const superint& b);
    superint& operator%=(const superint& b);

    //基础运算符
    static void divmod(const superint& a,const superint& b,superint& q,superint& s);//求余和商，在外部要定义两个箱子来接收余和商
    friend superint operator+(const superint& a,const superint& b);
    friend superint operator-(const superint& lhs, const superint& rhs);
    friend superint operator*(const superint& lhs, const superint& rhs);
    friend superint operator/(const superint& lhs, const superint& rhs);
    friend superint operator%(const superint& lhs, const superint& rhs);


private:
    bool neg=false;
    vector<int> num;
    int abscmp(const superint& b)const;//返回值-1,0,1,分别表示小于，等于，大于
    static superint absadd(const superint& a,const superint& b);
    static superint abssub(const superint& a,const superint& b);
    static superint absmul(const superint& a,const superint& b);
    static superint mulsmall(const superint& a,int b);
    static void absdivmod(const superint& a,const superint& b,superint& q,superint& s);
    void trim();
};

//开始一步步实现了
//两个构造函数
superint::superint(long long a){
    neg=a<0? true:false;
    unsigned long long b= a<0? -(unsigned long long)a:(unsigned long long)a;
    while(b>0){
        num.push_back(b%10);
        b/=10;
    }
}

superint::superint(const string& a){
    //if(a.empty())不能用empty来说明是空参，因为有前导和后导的空白会使错误
    size_t begin=0;
    size_t end=a.size();//双指针取出前后导空白
    while(begin<end&&isspace(a[begin])){
        begin++;
    }while(end>begin&&isspace(a[end-1])){
        end--;
    }
    //取出前后导空白之后还是不能直接判断是否为空，有符号
    if(a[begin]=='-'){neg=true;begin++;}//有符号，就跳过
    if(begin==end){//这个时候还是空就说明输入有问题了
        throw invalid_argument("字符串为空或者只有符号");
    }
    //现在开始遍历了，遍历过程中还有判断是否是数字
    //有三种方法遍历，因为要求高位在后，可以正向遍历后reverse防止溢出，也可以反向遍历，但必须强转为int或者用.rbegin()来
    //豪情在天，我当然用迭代器
    for(auto it=a.rbegin()+(a.size()-end);it!=a.rend()-begin;it++){//看到了吗，这里rbegin的运算逻辑可以说反转或者继承了
        if(!isdigit(*it)){
            throw invalid_argument("输入字符串有非数字");
        }
        num.push_back(*it-'0');
    }
    this->trim();//虽然这里直接写可以，但是加一个this指针可以增强可读性
}

void superint::trim(){//但这一个函数就学到了.back()和.pop_back()两种方法
    while(!num.empty()&&num.back()==0){
        num.pop_back();
    }
    if(num.empty()){
        neg=false;
    }//再次确定零不能带负号
}

// string superint::str()const{
//     if(num.empty()){
//         return "0";
//     }
//     string result="";
//     if(neg)result+="-";
//     for(auto it=num.rbegin();it!=num.rend();it++){
//         result+=*it+'0';
//     }
//     return result;
// }

//上一版其实已经很好了，但是要写得别人看得懂
string superint::str()const{
    //和规定一样，空即为零，因为其他形式的空已经抛异常了
    if(num.empty()){
        return "0";
    }
    
    string result="";
    if(neg)result.push_back('-');
    for(auto it=num.rbegin();it!=num.rend();it++){//依旧豪情在天的打法
        result.push_back(static_cast<char>(*it+'0'));
    }
    return result;
}

//构造，输出全部搞定
//接下来是比较运算符

int superint::abscmp(const superint& b)const{//既然传入的是带const属性的对象，那么这个对于这个对象的函数都必须承诺const才行，
    //也 就是digitCount()必须带上const标签，承诺不改变this指针的对象
    if(this->digitCount()!=b.digitCount()){
        return this->digitCount()>b.digitCount()? 1:-1;
    }
    else{
        for(int i=(int)this->digitCount()-1;i>=0;i--){
            if(num[i]==b.num[i]){
                continue;
            }else{
                return num[i]>b.num[i]? 1:-1;
            }
        }
        return 0;
    }
}


int superint::compare(const superint& b)const{
    if(this->neg==b.neg)return this->neg? -this->abscmp(b):this->abscmp(b);
    else return this->neg? -1:1;
}

bool operator!=(const superint& a,const superint& b){
    return a.compare(b)!=0;
}
bool operator==(const superint& a,const superint& b){
    return a.compare(b)==0;
}
bool operator>=(const superint& a,const superint& b){
    return a.compare(b)>=0;
}
bool operator<=(const superint& a,const superint& b){
    return a.compare(b)<=0;
}
bool operator>(const superint& a,const superint& b){
    return a.compare(b)>0;
}
bool operator<(const superint& a,const superint& b){
    return a.compare(b)<0;
}


//加减法
superint superint::absadd(const superint& a,const superint& b){
    size_t n1=a.num.size();
    size_t n2=b.num.size();

    superint result;
    int carry=0;
    int N=max(n1,n2);
    for(int i=0;i<N;i++){
        int x=carry;
        if(i<n1)x+=a.num[i];
        if(i<n2)x+=b.num[i];
        result.num.push_back(x%10);
        carry/=10;
    }
    if(carry)result.num.push_back(carry);
    result.trim();
    return result;
}

//其实这里应该要绝对值大的数减去绝对值小的数，但是显然可以交给调用者来解决
//这里就默认a绝对值更大吧
superint superint::abssub(const superint& a,const superint& b){
    superint result;
    int borrow=0;
    size_t n1=a.num.size();
    size_t n2=b.num.size();
    int N=max(n1,n2);
    for(int i=0;i<N;i++){
        int x=-borrow;
        if(i<n1)x+=a.num[i];
        if(i<n2)x-=b.num[i];
        if(x<0){
            borrow=1;
            result.num.push_back(x+10);
        }else{
            borrow=0;
            result.num.push_back(x);
        }
    }
    result.trim();
    return result;
}

superint operator+(const superint& a,const superint& b){
    
    if(a.neg==b.neg){
         superint result=superint::absadd(a,b);
         result.neg=a.neg;
         result.trim();
         return result;
    }
    if(a.abscmp(b)>=0){
            superint result =superint::abssub(a,b);
            result.neg=a.neg;
            result.trim();
            return result;
    }else{
        superint result=superint::abssub(b,a);
        result.neg=b.neg;
        result.trim();
        return result;
    }
}

superint operator-(const superint& a,const superint& b){
    if(a.neg!=b.neg){
        superint result=superint::absadd(a,b);
        result.neg=a.neg;
        result.trim();
        return result;
    }
    //若后续程序执行，一定是符号相同
    if(a.compare(b)>=0){//a的绝对值更大
        superint result=superint::abssub(a,b);
        result.neg=a.neg;
        result.trim();
        return result;
    }
    //若后续程序执行，那么b的绝对值更大
    superint result=superint::abssub(b,a);
    result.neg=b.neg;
    result.trim();
    return result;
}


//乘法
//小数乘高精度数
superint superint::mulsmall(const superint& a,int b){
    bool neg=b<0;
    b= b<0? -b:b;//取b的绝对值
    int c=b;
    int n1=0;//数b的位数，这里必须要先reserve了，或者初始化大小
    while(c>0){
        n1++;
        c/=10;
    }
    int n=(int)a.num.size();
    vector<int> result(n1+n);
//前置准备已经就绪，现在开始乘法

    int carry=0;
    for(int i=0;i<n;i++){
        int x=carry;
        x=x+b*a.num[i];
        result[i]+=x%10;
        carry=x/10;
    }
    while(carry>0){
        result[n++]+=carry%10;
        carry/=10;
    }
    superint re;
    re.num=move(result);
    re.neg=(neg==a.neg)? false:true;
    re.trim();
    return re;
}
//这里一不小心解决了符号问题，本来是绝对值相乘，用来给*重载的

//高精度数乘高精度数
superint superint::absmul(const superint& a,const superint& b){
    int n1=a.num.size();
    int n2=b.num.size();
    vector<int> result(n1+n2);
    //采取统一进位的方式，减少时间开销
    for(int i=0;i<n1;i++){
        for(int j=0;j<n2;j++){
            result[i+j]+=a.num[i]*b.num[j];
        }
    }
    int carry=0;
    for(int i=0;i<n1+n2;i++){
        result[i]+=carry;
        carry=result[i]/10;
        result[i]=result[i]%10;
    }
    superint re;
    re.num=move(result);
    re.trim();
    return re;
}


superint operator*(const superint& a,const superint& b){
    superint result;
    result=superint::absmul(a,b);
    if(a.neg==b.neg)result.neg=false;
    else result.neg=true;
    return result;
}


//除法，取余,求商
void superint::absdivmod(const superint& a,const superint& b,superint& q,superint& r){
    //如果除数是零，抛异常
    if(b.iszero()){
        throw domain_error("除数是零，错误");
    }
    //a是被除数，b是除数，q是商，r是余数
    q=superint();
    r=superint();//初始化

    if(a.abscmp(b)<1){
        r=a;
        return;
    }

    vector<int> quotient;
    superint rest;
    for(int i=static_cast<int>(a.num.size())-1;i>=0;i--){
        //先要构造好当前的被除数，因为要复用乘法和减法，必须用superint类储存
        rest.num.insert(rest.num.begin(),a.num[i]);//低位在前
        rest.trim();

        int best=0;
        int l=0;
        int r=9;
        while(l<=r){
            int mid=l+(r-l)/2;
            superint temp=mulsmall(b,mid);
            if(temp.abscmp(rest)<=0){
                best=mid;
                l=mid+1;
            }else{
                r=mid-1;
            }
        }
        //找到了商，插入，求余
        rest.num.push_back(best);
        if(best!=0){
            rest=abssub(rest,mulsmall(b,best));
        }
    }
    reverse(quotient.begin(),quotient.end());
    q.num=move(quotient);
    q.trim();
    r=rest;
    r.trim();
    q.neg=false;
    r.neg=false;

}

void superint::divmod(const superint& a, const superint& b,superint& q,superint& r){
    if(b.iszero()){
        throw domain_error("除数不能为零，错误");
    }
    bool neg1=a.neg;
    bool neg2=b.neg;
    superint::absdivmod(a,b,q,r);

    if(neg1==neg2){
        return;
    }else{
        if(neg1){
            q.neg=true;
            r.neg=true;
        }else{
            q.neg=true;
            r.neg=false;
        }
    }
}


