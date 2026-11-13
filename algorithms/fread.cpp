#include <cstdio>

namespace in{
    static int len=0,pos=0;
    static char buf[1<<16];
    int getchar(){
        if(len==pos){//读到了最后，再次读取一次
            len=fread(buf,1,sizeof(buf),stdin);
            pos=0;//从头开始读
            if(len==0)return -1;//没有了，一点都没有了
        }
        return buf[pos++]-'0';
    }

    int nextint(){
        int c=getchar();
        if(c<=0){
            if(c==-1)return -1;//与getchar读完时返回-1对应
            c=getchar();
        }
        int x=0;
        x=10*x+c;
        c=getchar();
        while(c>0){
            x=10*x+c;
        }
        return x;
    }
}