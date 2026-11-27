#include "ticket.h"

Ticket:: Ticket(){
   id =0;
   student_name = "";
   category = "";
   minutes_needed = 0;
}
Ticket:: Ticket(int id, const string& student_name, const string& category, int minutes_needed){
    this->id = id;
    this->student_name = student_name;
    this->category = category;
    this->minutes_needed = minutes_needed;
}

int Ticket::get_id() const{
    return id;
}

string Ticket::get_student_name() const{
    return student_name;
}
string Ticket::get_category() const{
    return category;
}
int Ticket::get_minutes_needed() const{
    return minutes_needed;
}