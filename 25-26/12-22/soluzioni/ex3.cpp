#include <iostream>
using namespace std;

const int MAX = 1024;

struct Stack {
    int s[MAX];
    int top;
};


struct Queue {
    Stack enqueueStack;
    Stack dequeueStack;
};

void initStack(Stack&);
bool isEmpty(Stack&);
void push(Stack&, int);
int pop(Stack&);

void initQueue(Queue&);
void enqueue(Queue&, int);
int dequeue(Queue&);

int main() {
    Queue q;
    initQueue(q);

    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);

    cout << dequeue(q) << endl;
    cout << dequeue(q) << endl;

    enqueue(q, 40);

    cout << dequeue(q) << endl;
    cout << dequeue(q) << endl;

    return 0;
}

void initStack(Stack& s) {
    s.top = -1;
}

bool isEmpty(Stack& s) {
    return s.top == -1;
}

void push(Stack& s, int value) {
    if(s.top == MAX - 1)
        return;

    s.s[++s.top] = value;
}

int pop(Stack& s) {
    if(isEmpty(s))
        return -1;

    return s.s[s.top--];
}

void initQueue(Queue& q) {
    initStack(q.enqueueStack);
    initStack(q.dequeueStack);
}

void enqueue(Queue& q, int value) {
    push(q.enqueueStack, value);
}

int dequeue(Queue& q) {
    if(isEmpty(q.dequeueStack)) {
        while(!isEmpty(q.enqueueStack))
            push(q.dequeueStack, pop(q.enqueueStack));
    }

    if(isEmpty(q.dequeueStack))
        return -1;

    return pop(q.dequeueStack);
}
