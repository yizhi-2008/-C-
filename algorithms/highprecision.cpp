#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

struct superint{
    vector<int> v;
    bool neg=false;

    superint(){};
    //long long
    superint(long long x){
        neg=x<0? true:false;
        unsigned long long a= x<0? -(unsigned long long)x:(unsigned long long)x;
        if(a==0)v.push_back(0);
        while(a>0){
            v.push_back(a%10);
            a/=10;
        }
    }

    //TODO:string，这里还是有漏洞的，像如果前面和后面都有空白呢，如果输入的字符串中包含非数字呢
    superint(const string& s){    
        int i=0;
        if(s[0]=='-'){
            neg=true;
            i=1;
        }
        for(int j=i;j<(int)s.size();j++){
            v.push_back(s[j]-'0');//注意s[]取出的是char类型，在后续运算的时候，会隐式转换成ASCLL码，所以要-'0'
        }
        reverse(v.begin(),v.end());
    }
    //规范输出string
    string str()const{
        string result;
        if(neg=='-')cout<<'-';
        for(auto it=v.rbegin();it!=v.rend();it++){
            result.push_back(static_cast<char>('0'+*it));       //result.push_back(v[]),it本质上是一个迭代器，与指针类似     
            //时刻注意着string类型的输入一定要是char和string
        }
        return result;
    }


    //构造结束，现在就是运算步骤，你也看到了，其实我们记录的是数的绝对值，符号是单独拿出来的，所以加减法就可以做出ifelse判断，实际上底层是绝对值的运算
    //首先要去除前导零，因为比较绝对值，我们想要先用.size()先比较位数，这样就简单许多；
    void trim(){
        while(!v.empty()&&v.back()==0){        //这里要先判断v是否为空，否则直接执行.back()会崩溃
            v.pop_back();
        }
    }

    //接下来是比较大小，先比较绝对值
  static  int ABScompare(const superint& a,const superint& b){
        if((int)a.v.size()!=(int)b.v.size()){
            return (int)a.v.size()<(int)b.v.size()? -1:1;
        }else{
            for(int i=(int)a.v.size()-1;i>=0;i--){
                if(a.v[i]!=b.v[i]){
                    return a.v[i]<b.v[i]? -1:1;
                }else{continue;}
            } return 0; //完全相等才触发
        }
    }

    //绝对值完了，接下来根据符号来判断大小了
   static int compare(const superint& a,const superint& b){    //注意看这个函数，如果要传两个参数，那该谁来调用它呢，答案是任何对象都不能调用！只能声明为静态函数，用::调用
        if(a.neg!=b.neg){                                           //其实我们还要防止隐式转化的话，还要一个explicit，但隐式转化就发生在int，可以比较
            return a.neg? -1:1;
        }else{
            if(a.neg==1){
                return -ABScompare(a,b);   //写到这里发现ABScompare没有const属性，意味着它可以修改对象，但是a，b是const属性，会报错
            }else{
                return ABScompare(a,b);
            }
        }
    }

    //认识到这种不便，我们刚好来实操一下函数的重载
    int compare(const superint& a)const{   //这种函数最好声明为const，与上面的static不同这里的const有用，因为有一个对象的this指针
        if(this->neg!=a.neg){
            return neg? -1:1;
        }else{
            if(neg==1){
                return ABScompare(*this,a);
            }else{
                return -ABScompare(*this,a);
            }
        }
    }

    //如果不想调用函数，毕竟我命名的函数名有点长，请叫我天才命名家。开个玩笑，我其实还会重载运算符，这样不就简单了
    //这里也终于填了前面的坑，为什么这些比较函数返回值是int？当然就是为了重载运算符方便！
    bool operator==(const superint& a){//这里创造一个只有一个参数的重载，其实是很不好的，毕竟程序默认的调用者是前者，那如果前者是一个数字呢？直接报错!
        return  this->compare(a)==0;                       //程序看见a<b==>a.operator==(b); 
    }
    //下面回归了双参数
    bool operator!=(const superint& a,const superint& b){
        return a.compare(b)!=0;
    }
    bool operator<(const superint& a,const superint& b){
        return a.compare(b)<0;
    }
    bool operator<=(const superint& a,const superint& b){
        return a.compare(b)<0||a.compare(b)==0;
    }
    bool operator>(const superint& a,const superint& b){
        return a.compare(b)>0;
    }
    bool operator>=(const superint& a,const superint& b){
        return a.compare(b)>0||a.compare()==0;
    }

    //哈哈哈，弄了这么久其实我们还没开始真正的运算呢，下面开始加减法的highprecision运算吧
    //同样的，我们先从绝对值开始，根据符号再调整
    const superint ABSadd(const superint& a){//返回结构体类型是为了为后面重载
            superint result;
            int carry=0;
            int n=max((int)this->v.size(),(int)a.v.size());
            for(int i=0;i<n;i++){
                int sum=carry;
                if(i<(int)this->v.size()){sum+=this->v[i];}
                if(i<(int)a.v.size()){sum+=a.v[i];}
                result.v.push_back(sum%10);
                carry=sum/10;
            }
            result.trim();
            return result;
    }

    const superint subadd(const superint& a){//不同的是这里要保证大的绝对值减去小的绝对值，幸运的是我在后面-运算符重载的时候会保证这一点
            superint result;
            int carry=0;
            int n=max((int)this->v.size(),(int)a.v.size());
            for(int i=0;i<n;i++){
                int sum=0;
                sum-=carry;
                if(i<(int)a.v.size()){
                    sum-=a.v[i];
                }
                sum+=this->v[i];
                if(sum>=0)carry=0;
                else {carry=1;sum+=10;}           //不要忘记了这里要进行结尾操作了
                result.v.push_back(sum);
            }
            result.trim();     //减法操作就一定要除去前导零了
            return result;
    }

    //接下来就是加减法操作的重头戏了，重载+-运算符
    const superint operator+(const superint& a,const superint& b){//注意了这里的赋值就要用到默认构造函数了
        
        if(a.neg==b.neg){
            superint result=a.ABSadd(b);
            result.neg=a.neg;
            result.trim();
    }else{
            if(ABScompare(a,b)>=0){
            superint result=a.subadd(b);
            result.neg=a.neg;
            result.trim();
                //return a.neg? -a.subadd(b):a.subadd(b);
            }else{
                superint result=b.superint(a);
                result.neg=b.neg;
                result.trim();
            }
        }
        return result;
    }

    const superint operator-(const superint& a,const superint& b){
        if(a.neg!=b.neg){
            superint result=a.ABSadd(b);
            result.neg=a.neg;
            result.trim();
        }else{
            if(ABScompare(a,b)>=0){
                superint result=a.subadd(b);
                result.neg=a.neg;
                result.trim();
            }else{
                superint result=b.subadd(a);
                result.neg=!a.neg;
                result.trim();
            }
        }
        return result;
    }

    


};