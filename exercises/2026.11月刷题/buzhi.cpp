    #include <iostream>
    #include <cctype>
    #include <string>
    using namespace std;

    int main(){
        int count1=0;
        string str;
        cin>>str;
        int R,L;
        int n=(int)str.size();
        for(int i=0;i<n;i++){
            if(str[i]=='@'){
                L=0;
                int l=i-1;
                while(l>=0){
                    if(isalnum(str[l])||str[l]=='_'){
                        if(isalpha(str[l]))L++;
                        l--;
                    }else break;
                }

                R=0;
                int r=i+1;
                while(r<n&&isalnum(str[r]))r++;
                if(r<n&&str[r]=='.'&&r>i+1){
                    r++;
                    while(isalpha(str[r])){
                        R++;
                        r++;
                    }
                }
                count1+=R*L;
            }
        }
        cout<<count1;
    }