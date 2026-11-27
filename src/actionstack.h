#define actionstack_h

#include "ticket.h"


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