#include <iostream>
using namespace std;

struct Node{
    int element;
    Node* next=nullptr;
};

Node* input(){
    Node* head=nullptr;
    Node* curhead=nullptr;
    int value;
    while(cin>>value&&value!=-1){
        Node* newnode=new Node();
        newnode->element=value;
        if(head==nullptr){
            head=newnode;
            curhead=head;
        }else{
            curhead->next=newnode;
            curhead=curhead->next;
        }
    }
    return head;
}

void sort(Node*& head){
    Node start;
    start.next=head;
    bool swapped=true;
    while(swapped){
        Node* curhead=&start;
        swapped=false;
        while(curhead->next!=nullptr&&curhead->next->next!=nullptr){
            Node* a=curhead->next;
            Node* b=a->next;
            if(a->element>b->element){
                curhead->next=b;
                a->next=b->next;
                b->next=a;
                curhead=a;
                swapped=true;
            }else{
                curhead=curhead->next;
            }
        }
    }
    head=start.next;
}

void insert(int index,int target,Node*& head){
    Node start;
    start.next=head;
    Node* curhead=&start;
    while(index-->0&&curhead!=nullptr){
        curhead=curhead->next;
    }
    Node* newnode =new Node();
    newnode->element=target;
    newnode->next=curhead->next;
    curhead->next=newnode;
    head=start.next;
}

void erase(int index,int count,Node*& head){
    Node start;
    start.next=head;
    Node* curhead=&start;
    while(index-->0&&curhead!=nullptr){
        curhead=curhead->next;
    }
    if(curhead==nullptr)return;
    Node* end_node=curhead->next;
    while(count-->0&&end_node!=nullptr){
        end_node=end_node->next;
    }
    Node* begin_node=curhead->next;
    while(begin_node!=end_node){
        Node* temp=begin_node->next;
        delete begin_node;
        begin_node=temp;
    }
    curhead->next=end_node;
    head=start.next;
}

Node* find(Node* head,int target){
    Node start;
    start.next=head;
    Node* curhead=&start;
    while(true){
        if(curhead->next==nullptr)return nullptr;
        Node* a=curhead->next;
        if(a->element==target)return curhead;
        curhead=curhead->next;
    }
}

void clear(Node* head){
    Node* curhead=head;
    while(curhead!=nullptr){
        Node* temp=curhead->next;
        delete curhead;
        curhead=temp;
    }
    head=nullptr;
}


void print(Node*& head){
    Node* curhead=head;
    while(curhead->next!=nullptr){
        cout<<curhead->element<<"->";
        curhead=curhead->next;
    }
    cout<<"nullptr";
}


void reverse(Node*& head){
    Node* curhead=nullptr,*nextnode=nullptr,*prevnode=nullptr;
    curhead=head;
    while(curhead->next!=nullptr){
        nextnode=curhead->next;
        curhead->next=prevnode;
        prevnode=curhead;
        curhead=nextnode;
    }
    curhead->next=prevnode;
    head=curhead;
}




int main(){
    Node* head;
    head=input();
}