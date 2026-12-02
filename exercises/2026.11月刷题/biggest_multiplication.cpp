// 最优拆分中不出现 \(1\)。

// 因子个数固定时，各因子应尽量接近。
// 因此最优形式是一个连续数列，或连续数列中间最多缺一个数。

// 因子个数应尽可能多。
// 最优拆分使用最大的可行数量 \(m\)，基础数列为
// \[
// 2,3,\ldots,m+1
// \]

// 用“删除 \(q\)，加入 \(q+r\)”处理余数。
// 为了使乘积最大，应取满足条件的最小值
// \[
// q=\max(2,m+2-r)
// \]
// 然后进行替换
// \[
// q\longmapsto q+r
// \]

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class superint{
    private:
    vector<int> v;
    public:
    superint(){};
    superint(const string& a){
        for(auto it=a.rbegin();it!=a.rend();it++){
            v.push_back(*it-'0');
        }
    }

    string str(){
        string a="";

        for(auto it=v.begin();it!=v.end();it++){
            a=to_string(*it)+a;
        }

        return a;
    }

    friend superint absadd(const superint& a,const superint& b){
        int n1=(int)a.v.size();
        int n2=(int)b.v.size();
        int n=max(n1,n2);

        superint result;

        int carry=0;
        for(int i=0;i<n;i++){
            int x=carry;
            if(i<n1)x+=a.v[i];
            if(i<n2)x+=b.v[i];
            result.v.push_back(x%10);
            carry=x/10;
        }

        if(carry)result.v.push_back(carry);
        return result;
    }

    friend superint abssmall(const superint& a,int b){
        vector<int> re;
        int n=(int)a.v.size();

        for(int i=0;i<n;i++){
            re.push_back(a.v[i]*b);
        }

        int carry=0;
        for(int i=0;i<n;i++){
            re[i]+=carry;
            carry=re[i]/10;
            re[i]=re[i]%10;
        }

        while(carry>0){
            re.push_back(carry%10);
            carry/=10;
        }
        superint result;
        result.v=move(re);
        return result;
    }
};


int main(){
    // superint A("133");superint B("123");
    // superint a=absadd(A,B);
    // superint b=abssmall(A,3);
    //     cout<<b.str();

    int n;
    cin>>n;

    superint result("1");
    superint cur("1");
   // cout<<result.str()<<"\n";
    for(int i=2;i<=n;i++){
        cur=abssmall(cur,i);
        result=absadd(result,cur);
       // cout<<cur.str()<<" "<<result.str()<<"\n";
    }
    cout<<result.str();
}