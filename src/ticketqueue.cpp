#include "ticketqueue.h"
#include <iostream>
using namespace std;

ticketqueue::ticketqueue(){
    front = nullptr;
    back = nullptr;
    count = 0;
};

ticketqueue::~ticketqueue(){
    while(front !=nullptr){
        Node* temp = front;
        front = front->next;
        delete temp;
    }
}

void ticketqueue::enqueue(const Ticket& t){
    Node* newnode = new Node(t);
    if(back==nullptr){
        front=back=newnode;
    }
    else{
        back->next = newnode;
        back = newnode;
    }
    count++;
}

bool ticketqueue::dequeue(Ticket& ot){
    if (front==nullptr) return false;

    Node* temp = front;
    ot = temp->data;
    front= front->next;
    if (front==nullptr) back = nullptr;
    delete temp;
    count--;

}
bool ticketqueue::isempty() const{
    return count==0;
}
int ticketqueue::size() const{
    return count;
}

void ticketqueue::print() const{
    if(isempty()){
        cout<<"queue is empty"<<endl;
        return;
    }
    int pos=1;
    for(Node*cur = front; cur!=nullptr; cur=cur->next){
        cout<<pos<<cur->data.get_id()<<" "<<cur->data.get_student_name()<<" "<<cur->data.get_category()<<" "<<cur->data.get_minutes_needed()<<endl;
        pos++; 
    }
}

int ticketqueue::search(int id)const{
    int pos=1;
    for(Node* cur = front; cur!=nullptr;cur=cur->next){
        if(cur->data.get_id()==id) return pos;
        pos++;
    }
    return -1;
}