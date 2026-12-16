#include <iostream>
using namespace std;

const int MAX = 1024;

bool isValid(char[]);
bool isOpening(char);
bool isMatching(char, char);

int main() {
    char sequence[MAX];

    cout << "Inserisci una sequenza di parentesi: ";
    cin >> sequence;

    if(isValid(sequence))
        cout << "Sequenza valida" << endl;
    else
        cout << "Sequenza non valida" << endl;

    return 0;
}

bool isValid(char sequence[]) {
    char stack[MAX];
    int top = -1;

    for(int i = 0; sequence[i] != '\0'; i++) {
        char c = sequence[i];

        if(isOpening(c)) {
            stack[++top] = c;
        }
        else {
            if(top == -1)
                return false;

            if(!isMatching(stack[top], c))
                return false;

            top--;
        }
    }

    return (top == -1);
}

bool isOpening(char c) {
    return c == '(' || c == '[' || c == '{';
}

bool isMatching(char open, char close) {
    return (open == '(' && close == ')') || (open == '[' && close == ']') || (open == '{' && close == '}');
}
