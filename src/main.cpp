#include <iostream>
#include <string>
#include "ticketqueue.h"
#include "actionstack.h"
using namespace std;

ticketqueue line;
ticketqueue served_list;
actionstack history;
int next_id =1;

void add_ticket(){
    Ticket t;
    t.id = next_id;
    next_id++;

    cout << "Student name: ";
    getline(cin>>ws, t.student_name);
    cout <<"Category: ";
    getline(cin>>ws, t.category);
    cout <<"minutes needed: ";
    cin>>t.minutes_needed;

    line.enqueue(t);
    history.push({"add",t,line.size()});
    cout<<"Added ticket #"<<t.id<<endl;
}

void serve_ticket(){
    Ticket t;
    if(!line.dequeue(t)){
        cout<<"No tickets to serve"<<endl;
        return;
    }
    served_list.enqueue(t);
    history.push({"serve",t,1});
    cout <<"Served ticket #"<<t.id<<" "<<t.student_name<<endl;
}

int main(){
    string cmd;
    while(true){
        cin>>cmd;

        if(cmd == "add"){
            add_ticket();
        }
        else if(cmd=="serve"){
            serve_ticket();
        }
        else if(cmd=="print"){
            line.print();
        }
        else if(cmd=="quit"){
            break;
        }
        else{
            cout<<"Unknown command"<<endl;
        }
    }
    return 0;
} 