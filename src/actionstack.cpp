#include "actionstack.h"
#include<iostream>
using namespace std;


actionstack::~actionstack(){
    while(top!=nullptr){
        actionnode* temp = top;
        top = top->next;
        delete temp;
    }
}

void actionstack::push(action a){
    actionnode* newnode = new actionnode;
    newnode->data = a;
    newnode->next = top;
    top = newnode;
    count++;
}

bool actionstack::pop(action& out){
    if(top==nullptr) return false;

    actionnode* temp = top;
    out = temp->data;
    top = top->next;
    delete temp;
    count--;
    return true;
}
bool actionstack::isempty(){
    return count==0;
}
int actionstack::size(){
    return count;
}