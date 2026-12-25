#include <iostream>
#include <vector>
using namespace std;


int main(){
    int n;
    cin>>n;
    vector<int> v(n),ans(n),st;

    for(int i=0;i<n;i++){
        cin>>v[i];
    }

    for(int i=n-1;i>=0;i--){
        while(!st.empty()&&v[i]>=v[st.back()])st.pop_back();//这里就保证了st前面的数据都大于当前的处理的数字.且位置也更靠前
        ans[i]=st.empty()? 0:st.back()+1;
        st.push_back(i);
    }
    for(int i=0;i<n;i++){
        cout<<ans[i]<<" ";
    }
}