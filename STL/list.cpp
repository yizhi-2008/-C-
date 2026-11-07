#include <iostream>
using namespace std;

struct Node{
    int element;
    Node* next=nullptr;
};

Node* input(){
    Node* head=nullptr;
    Node* tail=nullptr;
    int value;
    while(cin>>value&&value!=-1){
        Node* newnode=new Node;
        newnode->element=value;
        if(head==nullptr){
            head=newnode;
            tail=newnode;
        }else{
            tail->next=newnode;
            tail=newnode;
        }
    }
    return head;
}

void sort(Node*& head){
    //Node* curhead=nullptr;
    Node* start=new Node;
    start->next=head;
    bool swapped=true;
    while(swapped){
        swapped=false;
        Node* curhead=start;
        Node* a=nullptr;
        Node* b=nullptr;
        while(curhead->next!=nullptr&&curhead->next->next!=nullptr){
            a=curhead->next;
            b=a->next;
            if(a->element>b->element){
                curhead->next=b;
                a->next=b->next;
                b->next=a;

                swapped=true;
                curhead=a;
            }else{
                curhead=curhead->next;
            }
        }
    }
    delete start;
}

    // void insert_A(int n,Node*& head,int target){总的来说这种写法就是容易出错，不建议用，还是用一个哨兵指针方便
    //     Node* curhead=head;
    //     Node* newnode=new Node;
    //     newnode->element=target;
    //     if(n==0){
    //         head=newnode;
    //     }else{
    //         while(--n>0&&curhead->next!=nullptr){//注意防止越界，如果越界了，就会在末尾插入
    //             curhead=curhead->next;
    //         }
    //     }
    //     newnode->next=curhead->next;
    //     curhead->next=newnode;
        
    // }
    void insert_B(int n,Node*& head,int target){
        Node* newnode=new Node();
        newnode->element=target;
        Node start;
        start.next=head;
        Node* curhead=&start;
        while(n-->0&&curhead->next!=nullptr){
            curhead=curhead->next;
        }
        newnode->next=curhead->next;
        curhead->next=newnode;
        head=start.next;
    }

void erase(int pos,int count,Node*& head){
    Node start;
    start.next=head;
    Node* curhead=&start;
    while(curhead->next!=nullptr&&pos-->0){
        curhead=curhead->next;
    }
    Node* del_start=curhead->next;
    Node* DEL1=curhead->next;  //链表是不连续的空间，所以只能用这种写法
    while(count-->0&&DEL1!=nullptr){//这样写对比上面insert的写法，就是能够删除最后一个节点
        DEL1=DEL1->next;
    }
    while(del_start!=DEL1){
        Node* temp;
        temp=del_start->next;
        delete del_start;
        del_start=temp;
    }
    curhead->next=DEL1;
    head=start.next;
}

Node* find(int target,Node* head){
    Node start;
    start.next=head;
    Node* curhead=&start;
    while(curhead->next!=nullptr&&curhead->next->element!=target){
        curhead=curhead->next;
    }
    if(curhead=&start)return nullptr;//特判，因为start是局部变量，会自动销毁，拿不到数据，这里也就损失了前驱指针，也产生了二义性
    if(curhead->next==nullptr)return nullptr;
    else  return curhead;
}




int main(){
    Node* head;
    head=input();
}