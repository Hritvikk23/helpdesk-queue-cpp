#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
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

void undo(){
    action a;
    if(!history.pop(a)){
        cout<<"Nothing to undo"<<endl;
        return;
    }
    Ticket t;
    int pos;

    if(a.type=="add"){
        line.remove_id(a.tkt.id,t,pos);
        next_id--;
        cout<<"Undo of ticket "<<a.tkt.id<<endl;
    }
    else if(a.type=="serve"){
        served_list.remove_id(a.tkt.id,t,pos);
        line.insert_at(a.tkt,1);
        cout<<"Undid serve: ticket"<<a.tkt.id<<endl;
    }
    else if(a.type=="cancel"){
        line.insert_at(a.tkt,a.pos);
        cout<<"Undo cancel: ticket"<<a.tkt.id<<" is back at position "<<a.pos<<endl;

    }
}

void load_file(){
    string filename;
    cin>>filename;

    ifstream file(filename);
    if(!file){
        cout<<"Could not open "<<filename<<endl;
        return;
    }
    string row;
    getline(file,row);

    int loaded=0;
    while(getline(file,row)){
        if(row.empty()) continue;

        stringstream ss(row);
        string id_text,minutes_text;
        Ticket t;

        getline(ss,id_text,',');
        getline(ss,t.student_name,',');
        getline(ss,t.category,',');
        getline(ss,minutes_text,',');

        t.id = stoi(id_text);
        t.minutes_needed=stoi(minutes_text);

        line.enqueue(t);
        if(t.id>=next_id) next_id = t.id+1;
        loaded++;
    }
    cout<<"Loaded "<<loaded<< " tickets"<<endl;
}

void save_file(){
    string filename;
    cin>>filename;

    if(line.save(filename)) cout<<"Saved queue to "<<filename<<endl;
    else cout<<"Could not save to "<<filename<<endl;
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
        else if(cmd=="undo"){
            undo();
        }
        else if(cmd=="load"){
            load_file();
        }
        else if(cmd=="save"){
            save_file();
        }
        else{
            cout<<"Unknown command"<<endl;
        }
    }
    return 0;
} 