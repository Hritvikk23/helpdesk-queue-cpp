#define TICKETQUEUE_H

#include "ticket.h"
using namespace std;

class ticketqueue{
private:
    class Node{
    public:
        Ticket data;
        Node* next;
        Node(const Ticket& t){
            data = t;
            next = nullptr;
        }
    };
    Node* front;
    Node* back;
    int count;;

public:
    ticketqueue();
    ~ticketqueue();
    ticketqueue(const ticketqueue&) = delete;
    ticketqueue& operator = (const ticketqueue&) = delete;

    void enqueue(const Ticket& t);
    bool dequeue(Ticket& ot);
    bool isempty() const;
    int size() const;
    void print() const;
    int search(int id) const;
};


