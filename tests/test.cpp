#include <iostream>
#include <cassert>
#include <string>
#include <vector>
#include "ticketqueue.h"
#include "actionstack.h"
using namespace std;

Ticket make(int id, int minutes) {
    return Ticket{id, "Student " + to_string(id), "test", minutes};
}


void check_order(ticketqueue& q, vector<int> expected) {
    assert(q.size() == (int)expected.size());
    for (int id : expected) {
        Ticket t;
        assert(q.dequeue(t));
        assert(t.id == id);
    }
    assert(q.isempty());
}

void fill(ticketqueue& q, int n) {
    for (int i = 1; i <= n; i++) q.enqueue(make(i, 10));
}

void test_empty_queue() {
    ticketqueue q;
    Ticket t;
    int wait, pos;

    assert(q.isempty());
    assert(q.size() == 0);
    assert(!q.dequeue(t));
    assert(q.search_id(1, wait) == -1);
    assert(q.search_name("Nobody", wait) == -1);
    assert(!q.remove_id(1, t, pos));
    cout << "empty queue: passed" << endl;
}

void test_one_ticket() {
    ticketqueue q;
    Ticket t;
    int wait;

    q.enqueue(make(1, 5));
    assert(!q.isempty());
    assert(q.size() == 1);
    assert(q.search_id(1, wait) == 1);
    assert(wait == 0);

    assert(q.dequeue(t));
    assert(t.id == 1);
    assert(q.isempty());

    // queue still works after becoming empty (back was reset)
    q.enqueue(make(2, 5));
    check_order(q, {2});
    cout << "one ticket: passed" << endl;
}

void test_many_tickets() {
    ticketqueue q;
    int wait;

    for (int i = 1; i <= 100; i++) q.enqueue(make(i, 1));
    assert(q.size() == 100);
    assert(q.search_id(100, wait) == 100);
    assert(wait == 99);   // 99 tickets of 1 minute in front

    vector<int> expected;
    for (int i = 1; i <= 100; i++) expected.push_back(i);
    check_order(q, expected);
    cout << "many tickets: passed" << endl;
}

void test_search_wait() {
    ticketqueue q;
    int wait;

    q.enqueue(Ticket{1, "Ana", "password", 5});
    q.enqueue(Ticket{2, "Ben", "printer", 15});
    q.enqueue(Ticket{3, "Chen", "wifi", 10});

    assert(q.search_id(3, wait) == 3);
    assert(wait == 20);
    assert(q.search_name("Ben", wait) == 2);
    assert(wait == 5);
    cout << "search wait: passed" << endl;
}

void test_cancel_front() {
    ticketqueue q;
    Ticket t;
    int pos;
    fill(q, 5);

    assert(q.remove_id(1, t, pos));
    assert(t.id == 1 && pos == 1);
    check_order(q, {2, 3, 4, 5});
    cout << "cancel front: passed" << endl;
}

void test_cancel_middle() {
    ticketqueue q;
    Ticket t;
    int pos;
    fill(q, 5);

    assert(q.remove_id(3, t, pos));
    assert(t.id == 3 && pos == 3);
    check_order(q, {1, 2, 4, 5});
    cout << "cancel middle: passed" << endl;
}

void test_cancel_rear() {
    ticketqueue q;
    Ticket t;
    int pos;
    fill(q, 5);

    assert(q.remove_id(5, t, pos));
    assert(t.id == 5 && pos == 5);
    q.enqueue(make(6, 10));   // back must have moved correctly
    check_order(q, {1, 2, 3, 4, 6});
    cout << "cancel rear: passed" << endl;
}

void test_insert_at() {
    ticketqueue q;
    fill(q, 3);                    // 1 2 3

    q.insert_at(make(10, 1), 1);   // front:  10 1 2 3
    q.insert_at(make(20, 1), 3);   // middle: 10 1 20 2 3
    q.insert_at(make(30, 1), 6);   // rear:   10 1 20 2 3 30
    check_order(q, {10, 1, 20, 2, 3, 30});
    cout << "insert at: passed" << endl;
}

// ---------- stack tests ----------

void test_empty_stack() {
    actionstack s;
    action a;

    assert(s.isempty());
    assert(s.size() == 0);
    assert(!s.pop(a));
    cout << "empty stack: passed" << endl;
}

void test_one_action() {
    actionstack s;
    action a;

    s.push({"add", make(1, 5), 1});
    assert(s.size() == 1);
    assert(s.pop(a));
    assert(a.type == "add" && a.tkt.id == 1 && a.pos == 1);
    assert(s.isempty());
    cout << "one action: passed" << endl;
}

void test_many_actions() {
    actionstack s;
    action a;

    for (int i = 1; i <= 100; i++) s.push({"add", make(i, 1), i});
    assert(s.size() == 100);

    // last in, first out
    for (int i = 100; i >= 1; i--) {
        assert(s.pop(a));
        assert(a.tkt.id == i);
    }
    assert(s.isempty());
    cout << "many actions: passed" << endl;
}

int main() {
    test_empty_queue();
    test_one_ticket();
    test_many_tickets();
    test_search_wait();
    test_cancel_front();
    test_cancel_middle();
    test_cancel_rear();
    test_insert_at();

    test_empty_stack();
    test_one_action();
    test_many_actions();

    cout << "\nAll tests passed" << endl;
    return 0;
}