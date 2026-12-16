#include <iostream>
#include <cstring>
using namespace std;

const unsigned int STRING_SIZE = 32;
const unsigned int NUM_QUEUES = 3;

struct Customer {
    char name[STRING_SIZE];
    
    Customer* next;
};

struct Queue {
    Customer* head;
    Customer* tail;

    int size;
};

void initQueue(Queue&);
void enqueue(Queue&, const char*);
void dequeue(Queue&);
void printQueue(const Queue&);

void enqueueCustomer(Queue [], const char*);
void serveCustomer(Queue []);
void printReception(Queue []);

int main() {
    Queue reception[NUM_QUEUES];

    for(int i = 0; i < NUM_QUEUES; i++) {
        initQueue(reception[i]);
    }

    enqueueCustomer(reception, "1");
    enqueueCustomer(reception, "2");
    enqueueCustomer(reception, "3");
    enqueueCustomer(reception, "4");
    printReception(reception);
    cout << endl;

    serveCustomer(reception);
    printReception(reception);
    cout << endl;

    serveCustomer(reception);
    printReception(reception);
    cout << endl;
    
    for(int i = 0; i < 3; i++) {
        while(reception[i].head != nullptr) {
            dequeue(reception[i]);
        }
    }

    return 0;
}

void initQueue(Queue& q) {
    q.head = nullptr;
    q.tail = nullptr;
    q.size = 0;
}

void enqueue(Queue& q, const char* name) {
    Customer* newCustomer = new Customer;
    strcpy(newCustomer->name, name);
    newCustomer->next = nullptr;

    if(q.head == nullptr) {
        q.head = newCustomer;
        q.tail = newCustomer;
    }
    else {
        q.tail->next = newCustomer;
        q.tail = newCustomer;
    }

    q.size++;
}

void dequeue(Queue& q) {
    if(q.head == nullptr)
        return;

    Customer* temp = q.head;
    q.head = q.head->next;

    if(q.head == nullptr)
        q.tail = nullptr;

    delete temp;

    q.size--;
}

void printQueue(const Queue& q) {
    Customer* current = q.head;

    while(current != nullptr) {
        cout << current->name << ", ";
        current = current->next;
    }

    cout << endl;
}

void enqueueCustomer(Queue reception[NUM_QUEUES], const char* name) {
    int shortest = 0;

    for(int i = 1; i < NUM_QUEUES; i++) {
        if(reception[i].size < reception[shortest].size) {
            shortest = i;
        }
    }

    enqueue(reception[shortest], name);
}

void serveCustomer(Queue reception[NUM_QUEUES]) {
    for(int i = 0; i < NUM_QUEUES; i++) {
            dequeue(reception[i]);
    }
}

void printReception(Queue reception[NUM_QUEUES]) {
    for(int i = 0; i < 3; i++) {
        cout << "Coda " << i + 1 << ": ";
        printQueue(reception[i]);
    }
}
