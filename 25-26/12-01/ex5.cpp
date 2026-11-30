#include <iostream>
using namespace std;

int dim = 0;
const int CAP = 100;

void init(int* &);
void deinit(int* &);
bool push(int*, int);
bool pop(int*);
bool top(int*, int&);

int main() {
    int* s;

    init(s);

    push(s, 10);
    push(s, 20);
    push(s, 30);

    int val;

    if(top(s, val))
        cout << "Top: " << val << endl;

    pop(s);

    if(top(s, val))
        cout << "Top dopo pop: " << val << endl;

    deinit(s);

    return 0;
}

void init(int* &s) {
    s = new int[CAP];
}

void deinit(int* &s) {
    delete[] s;
    s = nullptr;
}

bool push(int* s, int val) {
    if(dim >= CAP)
        return false;
    
    s[dim++] = val;
    return true;
}

bool pop(int* s) {
    if(dim == 0)
        return false;

    dim--;
    return true;
}

bool top(int* s, int& val) {
    if(dim == 0)
        return false;

    val = s[dim - 1];
    return true;
}
