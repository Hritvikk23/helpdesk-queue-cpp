#ifndef ticket_h
#define ticket_h


#include <string>
using namespace std;

class Ticket{
public:
    int id=0;
    string student_name;
    string category;
    int minutes_needed=0;
};

#endif