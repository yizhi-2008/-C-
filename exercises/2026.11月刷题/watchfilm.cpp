#include <cstdio>

int language[1001];
int audio[10000],caption[10001];

namespace in{
    int pos,len;
    static char buf[1<<16];
    inline int getchar(){
        if(pos==len){
            len=fread(buf,1,sizeof(buf),stdin);
            pos=0;
            if(len==0)return -1;
        }
        return buf[pos++];
    }
    int nextint(){
        char c=getchar();
        if(c<=' ')c=getchar();
        int x=c-'0';
        c=getchar();
        while(c>' '){x=x*10+(c-'0');c=getchar();}
    }
}


int main(){
    
}