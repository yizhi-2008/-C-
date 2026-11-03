    #include <iostream>
    #include <vector>
    #include <iomanip>
    using namespace std;

    int main(){
        int n;
        cin>>n;
        vector<vector<int>> v(n,vector<int>(n));
        int right=n-1;
        int left=0;
        int ceiling=0;
        int floor=n-1;
        int num=1;
        
        while(num<=n*n){
            for(int i=left;i<=right;i++){
                v[ceiling][i]=num;
                num++;
            }
            ceiling++;

            for(int i=ceiling;i<=floor;i++){
                v[i][right]=num;
                num++;
            }
            right--;

            for(int i=right;i>=left;i--){
                v[floor][i]=num;
                num++;
            }
            floor--;

            for(int i=floor;i>=ceiling;i--){
                v[i][left]=num;
                num++;
            }
            left++;
        }
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                cout<<setfill(' ')<<setw(3)<<v[i][j];
            }
            cout<<"\n";
        }
    }