#include "ticketqueue.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

ticketqueue::~ticketqueue(){
    while(front !=nullptr){
        Node* temp = front;
        front = front->next;
        delete temp;
    }
}

void ticketqueue::enqueue(Ticket t){
    Node* newnode = new Node;
    newnode->data = t;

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
    return true;
}

bool ticketqueue::isempty(){
    return count==0;
}
int ticketqueue::size(){
    return count;
}

void ticketqueue::print(){
    if(isempty()){
        cout<<"queue is empty"<<endl;
        return;
    }
    int pos=1;
    int total = 0;
    Node* cur = front;
    while(cur!=nullptr){
        cout<<pos<<" "<<cur->data.id<<" "<<cur->data.student_name<<" "<<cur->data.category<<" "<<cur->data.minutes_needed<<endl;
        total = total+ cur->data.minutes_needed;
        cur=cur->next;
        pos++; 
    }
    cout<<"Total waiting minutes: "<<total<<endl;
}

int ticketqueue::search_id(int id, int& wait){
    int pos=1;
    wait =0;
    for(Node* cur = front; cur!=nullptr;cur=cur->next){
        if(cur->data.id==id) return pos;
        wait += cur->data.minutes_needed;
        pos++;
    }
    return -1;
}
int ticketqueue::search_name(string name, int& wait){
    int pos=1;
    wait =0;
    for(Node* cur = front; cur!=nullptr;cur=cur->next){
        if(cur->data.student_name == name) return pos;
        wait += cur->data.minutes_needed;
        pos++;
    }
    return -1;
}

bool ticketqueue::remove_id(int id, Ticket& out, int& pos){
    Node* prev = nullptr;
    Node* cur = front;
    pos =1;

    while(cur != nullptr && cur->data.id !=id){
        prev = cur;
        cur = cur->next;
        pos++;
    }
    if (cur==nullptr) return false;
    if (prev==nullptr) front = cur->next;
    else prev->next = cur->next;

    if(cur==back) back=prev;

    out = cur->data;
    delete cur;
    count--;
    return true;

}

void ticketqueue::insert_at(Ticket t, int pos){
     if (pos<=1 || front==nullptr){
        Node* newnode = new Node;
        newnode->data = t;
        newnode->next = front;
        front=newnode;
        if(back==nullptr) back=newnode;
        count++;
        return;
     }
     if(pos>count){
        enqueue(t);
        return;
     }
     Node* prev = front;
     for(int i=1;i<pos-1;i++){
        prev = prev->next;
     }
     Node* newnode = new Node;
     newnode->data = t;
     newnode->next = prev->next;
     prev->next = newnode;
     count++;
}

bool ticketqueue::save(string filename){
    ofstream file(filename);
    if(!file) return false;
    file<<"id,student_name,category,minutes_needed"<<endl;
    for(Node* cur = front; cur!=nullptr; cur= cur->next){
        file<<cur->data.id<<" "<<cur->data.student_name<<" "<<cur->data.category<<" "<<cur->data.minutes_needed<<endl;
    }
    return true;
}