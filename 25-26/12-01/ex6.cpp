#include <iostream>
using namespace std;

int start = 0, dim = 0;
const int CAP = 100;

void init(int* &q) {
    q = new int[CAP];
}

void deinit(int* &q) {
    delete[] q;
    q = nullptr;
}

bool enqueue(int* q, int val) {
    if(dim >= CAP)
        return false;

    int end = (start + dim++) % CAP;
    q[end] = val;

    return true;
}

bool dequeue(int* q) {
    if(dim == 0)
        return false;

    start = (start + 1) % CAP;
    dim--;

    return true;
}

bool first(int* q, int& val) {
    if(dim == 0)
        return false;

    val = q[start];

    return true;
}

int main() {
    int* q;

    init(q);

    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);

    int val;
    if(first(q, val))
        cout << val << endl;

    dequeue(q);

    if(first(q, val))
        cout << val << endl;

    deinit(q);
}
