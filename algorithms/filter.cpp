//求因数的和
//求因数的个数
//把质数筛出来




#include <iostream>
#include <vector>
using namespace std;

bool composite[88888];

//普通埃氏筛,true表示是合数，false是素数
for(int i=2;i*i<=N;i++){
    if(!composite[i]){//已经是合数的情况下，因为可以分解成两个质数相乘，说明它本身及其倍数都已经记录过了
        for(int j=i*i;j<=N;j+=i){//内层从i*i开始，i*(i-1)这些，交换一下（i-1)i,已经被记录了
            composite[j]=true;
        }
    }
}


//奇数筛
//偶数除了2，都是合数，因此只需要在奇数里面查
//奇数从3开始，通项公式是2k+1
//根据整数除法向下取整的特性，n/2就是代表了这个数
for(int i=3;i*i<=N;i+=2){
    if(!composite[i/2]){//i=3会执行后续，i=9不会执行后续，因为，i=3的时候已经执行完了
        for(int j=i*i;j<=N;j+=2*i){
            composite[j/2]=true;//true是合数，false是质数
        }
    }
}


//轮式筛,继续细分，你会发现6k,6k+2,6k+3,6k+4这些都会被2,3整除，只需讨论6k+1和6k-1
//那么接下来就该考虑怎么遍历和记录6k+1和6k-1了
for(int i=5;i*i<=N;i+=6){//首先周期一定是6，i就是6k-1,i+2就是6k+1,写两个if分支就行
    if(!composite[i]){//聪明的你肯定发现了，/3后得到的正好是以1递增的索引，因为(6k+1)/3==2k,(6k-1)==2k-1
        for(int j=i*i;j<=N;j+=i){
            composite[j]=true
        }
    }
    if(!composite[i+2]){
        for(int j=(i+2)*(i+2);j<=N;j+=i+2){
            composite[j]=true;
        }
    }
}

//写到这里你也能发现规律了，就是从最小的i开始向上遍历，但是内循环因为合数的性质，永远只能在i为质数的时候执行
//每个合数都会被最小的质数因子筛掉



//线性筛（欧拉筛)，首先要使条件满足线性的要求
//思路就是，找出每一个素数，然后筛
//找素数简单，只要composite=false就行，说明它没有被比它小的素数筛掉，那么它就是素数
//难的就是筛了，因为有些数可能已经被更小的数筛掉了，那么

vector<int> prime;
for(int i=2;i*i<=N;i++){
    if(!composite[i]){
        prime.push_back(i);//从这里的证明可以看出来，这个筛法最重要的思想是通过“循环逻辑”来排除重复和找出质数
        //合数可以拆成比它小的质数乘以另外一个数，因此遍历到每一个i，如果它是合数，总有i=p*x，p是i的最小的质数因子，p>=2,即x<=i/2,那么在i=x这一轮的时候，对于任意质数q<p,x%q!=0,由p的最小性决定，如果存在
        //那么p应该等于q，所以p*x一定会被设置为true，这个时候
    }
    for(auto p:prime){
        if(p*i>N)break;
        composite[p*i]=true;
        if(i%p==0)break;//这一句说明了当p是i的因子时，内循环结束，因为此时如果不结束，遍历到下一个p1，p1*i的最小质数因子是p，这个合数不是被它的最小质数因子筛掉的
        
    }
}

for(int i=2;i<=N;i++){//i是作为某个质数的搭档，i*p=x,那么i<=x/2,这样每一个合数都会遍历到，但是质数表就不完整了
    if(!composite[i]){
        prime.push_back(i);
    }

    for(auto p:prime){
        if(p*i>N)break;
        composite[p*i]=true;
        if(i%p==0)break;//上面证明了这能保证每一个合数都由它最小的质数筛掉，比如合数r=p*q;p就是最小的质数，当内循环遍历比p小的质数的时候，一定不会有q%p1==0,如果有那么p就应该等于p1，所以会被p筛掉
        //如果这里内循环不停的话，就会出现i*p2被设置为合数，但是i的最小质数因子已经是p了，说明这个数的最小质数因子是p，在未来的某一次遍历中，就会被再次设置为合数
    }
}

//约束和筛,用埃氏筛实现
for(int i=1;i<=n;i++){
    for(int j=i;j<=n;j+=n){
        sum[j]+=i;
    }
}

for(int i=1;i<=n;i++){
    for(int j=i*2;j<=n;j+=i){
        sum[j]+=i;
    }
}
//用线性筛实现
//两个互质的数，他们的约数和的积等于积的约数和
vector<int> prime;//储存质数
vector<bool> np;//不是素数，就是合数
vector<int> pw;//储存了i的最小质数因子，从指数0~max的和
vector<int> sd;//储存了i的所有因子之和

for(int i=2;i<=N;i++){
    if(!np[i])prime.push_back(i);
    for(auto p:prime){
        if(i*p>N)break;
        np[i*p]=true;
        if(i%p==0){//此时的p保证是i的最小质数因子，由循环逻辑判断
            //现在更新sd和pw
            //对于pw，此时会在p[i]的基础上多了一个最小质数因子，
            pw[i*p]=pw[i]*p+1;
            //对于sd，把i中的p提出来，两个数就是互质的数了,设另外一个数是m，即m=
            //sd[i]=pw[i]*f(m)，sd[i*p]=pw[i*p]*f(m);
            sd[i*p]=pw[i*p]/pw[i]*sd[i];
            break;//保证每个合数被最小质数因数处理一次
        }else{//此时p比i的最小质数因子还要小，p和i包互质的
            pw[i*p]=1+p;
            sd[i*p]=(1+p)*sd[i];

        }
    }
}
//这个函数也是，每个函数都被最小的质数因子来计算一次，保证了线性


//求因数的个数
//埃氏筛

for(int i=1;i<=n;i++){
    for(int j=i;j<=n;j+=i){
        count[j]++;
    }
}

//线性筛
//当两个数互质的时候，因数个数和的积等于积的因数个数和
vector<int> prime;
vector<int> sd;//
vector<int> pw;
vector<bool> np;

for(int i=2;i<=N;i++){
    if(!=np[i])prime.push_back(i);
    for(auto p:prime){
        if(i*p>N)break;
        np[i*p]=true;
        if(i%p==0){//i的最小因数是p，可以将i*p中所有因数p都提出来，变成p^a*m,此时p^a与m互质
            //sd[i*p]=f(m)*sd[p^a];->pw[i*p]
            //sd[i]=f(m)*sd[p^(a-1)];->pw[i]
            sd[i*p]=sd[i]*pw[i*p]/pw[i];
            pw[i*p]=pw[i]+1;
            break;
        }else{//p比i的最小质数因子还要小，那么p与i就是互质的
            pw[p*i]=2;
            sd[p*i]=2*sd[i];

        }
    }
}
