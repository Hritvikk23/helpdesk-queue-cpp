#define TICKET_H

#include <string>
using namespace std;

class Ticket{
private:
    int id;
    string student_name;
    string category;
    int minutes_needed;

public:
    Ticket();
    Ticket(int id, const string& student_name, const string& category, int minutes_needed);

    int get_id() const;
    string get_student_name() const;
    string get_category() const;
    int get_minutes_needed() const;
};

