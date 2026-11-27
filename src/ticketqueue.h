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
    int search_id(int id, int& wait);
    int search_name(string name, int& wait);
    bool remove_id(int id, Ticket& out, int& pos);
    void insert_at(Ticket t, int pos);
    bool save(string filename);
};

#endif

