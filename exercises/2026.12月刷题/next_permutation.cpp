#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 尽量保留前面的数字
// 在尽量靠右的位置把某个数字改大
// 改大后的数字尽量小
// 后面的数字尽量小

void next(vector<int>& a){
    int n=(int)a.size();
    int i=n-2;
    while(i>=0&&a[i]>=a[i+1]){
        i--;//找到第一个升序对，在i后面是降序排列的，也就是后面的序列已经保证是字典序的最大值了
    }

    //要是序列更大，又要使这个差值尽可能的小
    //如果改前面的数字，再当前范围内可以获取更大序列的情况，显然不是最小变化
    //我能想到的提升最小的方法，就是在后续的数列中找到比a[i]大的最小值,然后交换
    //此时，仍然可以保证后续数列是降序排列的
    //那么后续数列就是该排序的字典序最大值，反转就是最小值
    int j=n-1;
    while(a[j]<a[i]){
        j--;
    }

    swap(a[i],a[j]);
    reverse(a.begin()+i+1,a.end());
}


int main(){
    int n,m;
    cin>>n>>m;
    vector<int> fin(n);
    for(int i=0;i<n;i++){
        cin>>fin[i];
    }
    for(int i=0;i<m;i++){
        next(fin);
    }

    for(auto x:fin){
        cout<<x<<" ";
    }
}