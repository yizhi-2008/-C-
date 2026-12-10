#include <bits/stdc++.h>
using namespace std;
map<string,int> mp={{"BangZhu",1},{"FuBangZhu",2},{"HuFa",3},{"ZhangLao",4},{"TangZhu",5},{"JingYing",6},{"BangZhong",7}};
struct B{string name,job;int con,rank;};

vector<B> run(vector<B> v, bool typo){
  stable_sort(v.begin(),v.end(),[&](const B&a,const B&b){
    int A=mp[a.job];
    int C=typo?mp[a.job]:mp[b.job];
    A=A<=2?A:3;
    C=C<=2?C:3;
    if(A!=C)return A<C;
    if(A==2&&C==2)return false;
    return a.con>b.con;
  });
  int idx=1;
  for(auto&x:v){
    if(mp[x.job]<=2) continue;
    if(idx<=2)x.job="HuFa";
    else if(idx<=6)x.job="ZhangLao";
    else if(idx<=13)x.job="TangZhu";
    else if(idx<=38)x.job="JingYing";
    else x.job="BangZhong";
    idx++;
  }
  return v;
}

int main(){
  mt19937 rng(987654321);
  for(int iter=0;iter<5000000;iter++){
    int n=4+rng()%8;
    vector<int> perm(n); iota(perm.begin(),perm.end(),0);
    shuffle(perm.begin(),perm.end(),rng);
    vector<B> v(n);
    vector<string> jobs(n,"BangZhong");
    jobs[perm[0]]="BangZhu";
    jobs[perm[1]]="FuBangZhu";
    jobs[perm[2]]="FuBangZhu";
    for(int i=0;i<n;i++){
      v[i].name="p"+to_string(i);
      v[i].job=jobs[i];
      v[i].con=rng()%20;
      v[i].rank=1+rng()%5;
    }
    auto u=run(v,true), f=run(v,false);
    map<string,string> ju,jf;
    for(auto&x:u)ju[x.name]=x.job;
    for(auto&x:f)jf[x.name]=x.job;
    if(ju!=jf){
      cout<<"MISMATCH iter "<<iter<<"\n";
      cout<<n<<"\n";
      for(auto&x:v)cout<<x.name<<" "<<x.job<<" "<<x.con<<" "<<x.rank<<"\n";
      cout<<"--- U ---\n"; for(auto&x:u)cout<<x.name<<" "<<x.job<<" "<<x.rank<<"\n";
      cout<<"--- F ---\n"; for(auto&x:f)cout<<x.name<<" "<<x.job<<" "<<x.rank<<"\n";
      return 0;
    }
  }
  cout<<"no mismatch\n";
}
