    #include <iostream>
    #include <string>
    #include <vector>
    #include <cctype>
    #include <queue>
    using namespace std;
    
    int dx[]={1,-1,0,0};
    int dy[]={0,0,-1,1};
    vector<vector<pair<int,int>>> tran(26);//映射关系
    int id(char c){
        return c-'A';
    }
    
    char chr(int n){
        return char(n+'A');
    }
    
    vector<string> mp;
    vector<vector<int>> cnt(301,vector<int>(301,-1));
    
    int main(){
        int r,c;
        cin>>r>>c;
        mp.resize(r);
    
        //cout<<id('H');
        int x,y;//记录现在的位置
        for(int i=0;i<r;i++){
            cin>>mp[i];
             for(int j=0;j<c;j++){
                 if(mp[i][j]>='A'&&mp[i][j]<='Z'){
                     tran[id(mp[i][j])].push_back({i,j});
                 }
                 else if(mp[i][j]=='@'){
                     x=i;y=j;
                 }
             }
        }
         cnt[x][y]=0;
    
       
        queue<pair<int,int>> q;
        q.push({x,y});
        while(!q.empty()){
            auto pos=q.front();
            q.pop();
            int x1=pos.first,y1=pos.second;//注意这里是bfs，走过的路不能再走了，但是我要怎么实现呢，诶，少了一个计数数组
            for(int i=0;i<4;i++){
                int nx=x1+dx[i];
                int ny=y1+dy[i];
                if(nx<0||nx>=r||ny<0||ny>=c)continue;
                if(mp[nx][ny]=='#')continue;
                //if(cnt[nx][ny]!=-1)continue;
                if(mp[nx][ny]=='='){
                    cout<<cnt[x1][y1]+1;
                    return 0;
                }//排除所有特殊事件
                if(isalpha(mp[nx][ny])){
                    //cnt[nx][ny]=cnt[x1][y1]+1;
                    int idx=id(mp[nx][ny]);
                    auto pos1=tran[idx][0],pos2=tran[idx][1];
                    int x0=pos1.first,y0=pos1.second;
                    int x2=pos2.first,y2=pos2.second;
                    if(nx==x0&&ny==y0){//说明这是穿梭的终点,开始写的&&发现同一行不同列缺被划分
                        if(cnt[x2][y2]!=-1)continue;
                        cnt[x2][y2]=cnt[x1][y1]+1;
                        q.push({x2,y2});
                    }else{
                        if(cnt[x0][y0]!=-1)continue;
                        cnt[x0][y0]=cnt[x1][y1]+1;
                        q.push({x0,y0});
                    }
                }else if(cnt[nx][ny]!=-1)continue;
                else if(mp[nx][ny]=='.'){
                    q.push({nx,ny});
                    cnt[nx][ny]=cnt[x1][y1]+1;
                }
            }
        }
    }
    
