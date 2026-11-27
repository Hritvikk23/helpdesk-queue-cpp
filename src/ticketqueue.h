#ifndef ticketqueue_h
#define ticketqueue_h
#include "ticket.h"
using namespace std;


class Node{
public:
    Ticket data;
    Node* next = nullptr;
};


class ticketqueue{
private:
    Node* front = nullptr;
    Node* back= nullptr;
    int count=0;

public:
    ~ticketqueue();

    void enqueue(Ticket t);
    bool dequeue(Ticket& ot);
    bool isempty();
    int size();
    void print();
    int search(int id);
};

#endif

