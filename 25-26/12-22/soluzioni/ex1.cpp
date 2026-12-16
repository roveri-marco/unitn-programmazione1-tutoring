#include <iostream>
using namespace std;

const int MAX = 1024;

void reverseNumber(char[], char[]);

int main(int argc, char* argv[]) {
    if(argc != 2) {
        cout << "Inserire un numero come argomento" << endl;
        return 1;
    }

    char result[MAX];

    reverseNumber(argv[1], result);

    cout << result << endl;

    return 0;
}

void reverseNumber(char input[], char result[]) {
    char stack[MAX];
    int top = -1;

    bool foundNonZero = false;

    for(int i = 0; input[i] != '\0'; i++) {
        if(foundNonZero) {
            stack[++top] = input[i];
        }
        else if(input[i] != '0') {
            foundNonZero = true;
            stack[++top] = input[i];
        }
    }

    int j = 0;

    while(top >= 0) {
        char c = stack[top--];

        if(j == 0 && c == '0')
            continue;

        result[j++] = c;
    }

    if(j == 0)
        result[j++] = '0';

    result[j] = '\0';
}
