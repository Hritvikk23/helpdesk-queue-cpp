# helpdesk-queue-cpp


A command-line help desk ticket system in C++.

## Problem

A university IT help desk receives requests all day like password resets, broken printers, Wi-Fi problems. All the tickets must be served in arrival order, agents must be able to undo their last action, and the manager should be able to search, cancel and print tickets at any time.

## Class design

| Class | Built as | Used for |
|---|---|---|
| `Ticket` | class with public fields | one request: id, student name, category, minutes needed |
| `ticketqueue` | singly linked list  | the waiting line |
| `actionstack` | linked list  | undo history |

## Class design

| Operation | Uses queue | Uses stack |
|---|:---:|:---:|
| `add` | Yes | Yes |
| `serve` | Yes | Yes |
| `cancel` | Yes | Yes |
| `undo` | Yes | Yes |
| `print` | Yes | No |
| `search id` / `search name` | Yes | No |
| `load` | Yes | No |
| `save` | Yes | No |

## Build and run

```bash
g++ -std=c++17 -Wall -Isrc src/ticketqueue.cpp src/actionstack.cpp src/main.cpp -o helpdesk
./helpdesk
```

Run the tests:

```bash
g++ -std=c++17 -Wall -Isrc src/ticketqueue.cpp src/actionstack.cpp tests/test.cpp -o run_tests
./run_tests
```

## Commands

| Command | What it does |
|---|---|
| `add` | add a new ticket (asks for name, category, minutes) |
| `serve` | serves the ticket at the front or basically the first |
| `print` | prints the list of waiting tickets and the total waiting minutes |
| `search id <id>` | shows the position and estimated wait |
| `search name <name>` | shows the position and estimated wait |
| `cancel <id>` | removes a ticket from the line |
| `undo` | reverses the last add or serve or cancel |
| `load <file>` | loads the tickets from a CSV file, in this case tickets.csv |
| `save <file>` | saves the waiting queue to a CSV file |
| `quit` | exit |

## CSV format

```
id,student_name,category,minutes_needed
1,Ana Lopez,password,5
2,Ben Carter,printer,15
3,Chen Wei,wifi,10
4,Dana Smith,password,5
5,Eli Brown,wifi,20

```

A sample day is in `data/tickets.csv`.

## Sample session


```
add
Student name: hritvik
Category: printer
minutes needed: 21 
Added ticket #1
load data/tickets.csv
Loaded 5 tickets
add
Student name: hrit
Category: laptop
minutes needed: 10
Added ticket #6
undo
Undo of ticket 6
print
1 1 hritvik printer 21
2 1 Ana Lopez password 5
3 2 Ben Carter printer 15
4 3 Chen Wei wifi 10
5 4 Dana Smith password 5
6 5 Eli Brown wifi 20
Total waiting minutes: 76
delete 1
Unknown command
Unknown command
cancel 1
Cancelled ticket: 1 hritvik
print
1 1 Ana Lopez password 5
2 2 Ben Carter printer 15
3 3 Chen Wei wifi 10
4 4 Dana Smith password 5
5 5 Eli Brown wifi 20
Total waiting minutes: 55
quit
```