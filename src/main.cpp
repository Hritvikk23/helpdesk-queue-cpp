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

void search_ticket(){
    string type;
    cin>>type;
    int pos; 
    int wait;

    if(type=="id"){
        int id;
        cin>>id;
        pos = line.search_id(id,wait);
    }
    else if(type=="name"){
        string name;
        getline(cin>>ws, name);
        pos = line.search_name(name,wait);
    }
    else{
        cout<<"Use search id or number"<<endl;  
        return;
    }
    if (pos==-1) cout <<"Ticket not found";
    else cout<<"Position: "<<pos<<" Estimated wait: "<<wait<<endl;
}


void cancel_ticket(){
    int id;
    cin>>id;

    Ticket t;
    int pos;

    if(!line.remove_id(id,t,pos)){
        cout<<"Ticket not found"<<endl;
        return;
    }
    history.push({"cancel",t,pos});
    cout<<"Cancelled ticket: "<<t.id<<" "<<t.student_name<<endl;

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
        else if(cmd=="search"){
            search_ticket();
        }
        else if(cmd=="quit"){
            break;
        }
        else if(cmd == "cancel"){
            cancel_ticket();
        }
        else{
            cout<<"Unknown command"<<endl;
        }
    }
    return 0;
} 