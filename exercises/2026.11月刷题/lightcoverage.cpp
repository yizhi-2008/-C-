#include <unordered_set>
#include <iostream>
using namespace std;

int main(){
    int n,m,k;
    cin>>n;
    cin>>m>>k;
    unordered_set<long long> st;
    auto add = [&](int x,int y){
        if(x>=0&&x<=n-1&&y>=0&&y<=n-1){
            st.insert((long long)x*n+y);
        }
    };

    int x1[]={0,0,0,0,-1,-1,-1,+1,+1,+1,-2,+2};
    int y1[]={-2,-1,+1,+2,-1,0,+1,-1,0,+1,0,0};
    int x2[24]={-2,-2,-2,-2,-2,-1,-1,-1,-1,-1,0,0,0,0,+1,+1,+1,+1,+1,+2,+2,+2,+2,+2};
    int y2[24]={-2,-1,0,+1,+2,-2,-1,0,+1,+2,-2,-1,+1,+2,-2,-1,0,+1,+2,-2,-1,0,+1,+2};
    int x,y;
    for(int i=0;i<m;i++){
        cin>>x>>y;
        x--;y--;
        st.insert((long long)x*n+y);
        for(int j=0;j<12;j++){
            add(x+x1[j],y+y1[j]);
        }
    }
    for(int j=0;j<k;j++){
        cin>>x>>y;
        x--;y--;
        st.insert((long long)x*n+y);
        for(int j=0;j<24;j++){
            add(x+x2[j],y+y2[j]);
        }
    }
    cout<<n*n-(int)st.size();
}