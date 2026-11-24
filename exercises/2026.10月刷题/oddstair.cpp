 #include <iostream>

long long memo[114514]={0};
long long memo1[1919810]={0};
long long stairs(int);
long long odd_stairs(int);

int main(){
    int n;
    std::cin>>n;
    std::cout<<odd_stairs(n);
}

long long stairs(int n){
    if(n==1)return 1;
    if(n==2)return 2;
    if(memo[n]!=0)return memo[n];
    return memo[n]=stairs(n-1)+stairs(n-2);
}

long long odd_stairs(int n){
    if(n==1)return 1;
    if(n==2)return 2;
    if(memo1[n]!=0) return memo1[n];
    return memo1[n]=stairs(n)-odd_stairs(n-1)-odd_stairs(n-2);
}