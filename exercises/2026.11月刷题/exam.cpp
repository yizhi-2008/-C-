#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int gettotal(long long n)
{
    int SUM = 0;
    while (n > 0)
    {
        SUM += n % 10;
        n /= 10;
    }
    return SUM;
}

// 建数组
static const int MAX_LEN = 19;
static const int MAX_SUM = 9 * MAX_LEN;

__int128 waycount[MAX_LEN][MAX_SUM];          // 路径数，也就是确定长度确定数位和的数字总数
__int128 wayanser[MAX_LEN][MAX_SUM][MAX_SUM]; // 答案总和，当跨越0的在后缀的时候使用

void buildwaycount()
{
    waycount[0][0] = 1; // 计数需要设置的特定变量
    for (int len = 1; len <= MAX_LEN; len++)
    {
        for (int S = 0; S <= 9 * len; S++)
        {
            for (int dight = 0; dight <= 9 && S >= dight; dight++) //
            {
                waycount[len][S] += waycount[len - 1][S - dight]; // 这里是把digit放在第一位组成新的数
            }
        }
    }
}

void buildwayanser()
{ // 这里是在考虑后缀和，len是后缀长度，total是后缀数位和
    for (int len = 1; len <= MAX_LEN; len++)
    {
        for (int total = 0; total <= len * 9; total++)
        {
            // 在第q个位置跨越零
            // 因为这个数组就是给在后缀跨越零的情况用的

            for (int q = 1; q < len; q++)
            {
                int restlen = len - q;

                for (int beforesum = 0; beforesum <= 9 * (q - 1); beforesum++)
                {

                    unsigned __int128 leftways = waycount[q - 1][beforesum];
                    if (leftways == 0)
                        continue;
                    // 当q==1，beforesum!=0时，leftways就为0，这个时候跳过是什么意思，意味着不存在，跳过省去开销

                    // 状态不可达时跳过,方案数为零时跳过

                    for (int digit = 1; digit <= 9; digit++)
                    { // 注意q不能取零
                        int aftersum = beforesum + digit;
                        int restsum = total - aftersum;

                        if (restsum < 0 || restsum > restlen * 9)
                        {
                            continue; // 前缀已经确定，这里可以看出，应该是在寻找符合条件的后缀，不对，不是寻找，而是记录
                        }

                        unsigned __int128 rightways = waycount[restlen][restsum];
                        if (rightways == 0)
                            continue;

                        unsigned allways = leftways * rightways;

                        int lowoffset = max(1, 2 * beforesum + 1);
                        int highoffset = min(2 * aftersum, total);

                        for (int offset = lowoffset; offset <= highoffset; offset++)
                        {
                            int curbest = min(offset - 2 * beforesum, 2 * aftersum - offset);
                            wayanser[len][total][offset] += (__int128)curbest * allways; //+=十分关键，因为分了不同的情况考虑，不能覆盖
                        }
                    }
                }
            }
            // 到最后的位置仍然没有跨越0
            for (int beforesum = 0; beforesum <= 9 * (len - 1); beforesum++)
            {
                int lastdigit = total - beforesum;

                if (lastdigit < 0 || lastdigit > 9)
                {
                    continue;
                }

                unsigned __int128 leftways = waycount[len - 1][beforesum];
                int lowoffset = min(1, beforesum * 2 + 1);
                for (int offset = lowoffset; offset <= total; offset++)
                {
                    int curbest = offset - 2 * beforesum;
                    wayanser[len][total][offset] += curbest * leftways;
                }
            }
        }
    }
}


__int128 countblock(const vector<int>& fixedprefixsum,int suffiexlen){
    int fixedlen=(int)fixedprefixsum.size()-1;
    
    if(suffiexlen==0){//没有后缀了，当前是一个确定的数
        if(fixedlen<2)return 0;

        int total=fixedprefixsum.back();
        int answer=total;//只是取个最大值，后面遍历找到最小值而已,
        //但是为什么这里answer只需要int就行，应该跟使用场景或者递归有关
        //哈哈，因为只有一个数字，再大也就那么点

        //找到最小的g
        for(int i=1;i<fixedlen;i++){
            answer=min(answer,abs(2*fixedprefixsum[i]-total));
        }

        return answer;

    }

    int fixedsum=fixedprefixsum.back();//还有后缀时，先记录一下前缀长度

    __int128 answer=0;

    //遍历后缀的长度和总和了
    //你想想，如果后缀长度是5，你会怎么遍历，想想这里是怎么分块的（很显然，你不会知道，因为分块的细节在调用者函数里面)
    for(int suffiexsum=0;suffiexsum<=9*suffiexlen;suffiexsum++){
        //先看看前缀是不是已经跨越零了
        int total=suffiexsum+fixedsum;

        int firstnotneg=-1;
        for(int i=1;i<=fixedlen;i++){
            if(2*fixedprefixsum[i]>=total){
                firstnotneg=i;
                break;
            }
        }
        __int128 ways=waycount[suffiexlen][suffiexsum];
        //先记录后缀的路径数，即总数

        if(ways==0)continue;
        if(firstnotneg!=-1){
            //在前缀找到了
            if(firstnotneg==1){//显然了，第一位就大于零很特殊，意味着它没有小于零的部分，这个时候最小
                answer+=ways*(2*fixedprefixsum[1]-total);
            }else{
                //不是第一位了
                int best=min(total-2*fixedprefixsum[firstnotneg-1],2*fixedprefixsum[firstnotneg]-total);
                answer+=best*ways;
            }

        }else{
            //前缀没有找到，在后缀里面找，后缀知道了长度，总和，显然也知道了偏移量

            answer+=wayanser[suffiexlen][suffiexsum][suffiexsum-fixedsum];
        }
    }
    //搞定了，返回answer
    return answer;

}


__int128 prefixanswer(unsigned long long n){
    if(n<10)return 0;

    string limit=to_string(n);
    int length=(int)limit.size();
    __int128 answer=0;
    
    //接下来就要分块求和了
    //先从最位数更小的开始
    for(int len=2;len<n;len++){
        //用到countblcok，就要先构造出一个vector
        for(int digit=1;digit<=9;digit++){
            vector<int> v={0,digit};
            answer+=countblock(v,len-1);
        }
    }

    //数位相同时
    vector<int> v={0};
    for(int i=0;i<length;i++){
        int low=i==1? 1:0;
        int high=limit[i]-'0';

        for(int j=low;j<high;j++){
            v.push_back(v.back()+j);
            answer+=countblock(v,length-1-i);
        }
        //这里最高数不取，逻辑上是：124132，在填入第二位时，如果填入了2，也就是j可以取high时，根据countblock，后面的数可以随便填，会出现124144等也算作了
        //结束了一位的填入，就在v线2弹出最后一位，在塞入high
        v.pop_back();
        v.push_back(high);
    }

    //124131就停了，这里停是不会计入answer了，但是v已经代表了124132
    answer+=countblock(v,0);

    return answer;

}



int main(){
    int n;
    cin>>n;

    unsigned long long l,r;

    for(int i=0;i<n;i++){
        cin>>l>>r;

        __int128 a=prefixanswer(r)-prefixanswer(l-1);

        string b="";
    
        
    }
}