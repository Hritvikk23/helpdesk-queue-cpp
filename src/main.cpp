#include <iostream>
#include "ticketqueue.h"
#include "actionstack.h"

using namespace std;

int main(){
    ticketqueue q;
    q.enqueue({1, "Ana", "password", 5});
    q.enqueue({2, "Ben", "printer", 15});
    q.enqueue({3, "Chen", "wifi", 10});
    q.print();

    cout << "Ticket 2 is at position " << q.search(2) << "\n";

    Ticket served;
    q.dequeue(served);
    cout << "Served #" << served.id << "\n";
    q.print();

    actionstack s;
    s.push({"serve", served, 1});
    cout << "Stack size: " << s.size() << "\n";
    return 0;
} 