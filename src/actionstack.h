#ifndef actionstack_h
#define actionstack_h
#include<iostream>
#include<string>
#include "ticket.h"
using namespace std;


class action{
public:
    string type;
    Ticket tkt;
    int pos=0;
};

class actionnode{
public:
    action data;
    actionnode* next = nullptr;
};


class actionstack{
private:
    actionnode* top= nullptr;
    int count=0;
public:
    ~actionstack();
    void push(action a);
    bool pop(action& out);
    bool isempty();
    int size();
};

#endif