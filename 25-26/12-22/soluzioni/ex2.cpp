#include <iostream>
using namespace std;

const int MAX = 1024;

bool isPalindrome(char[]);

int main() {
    char word[MAX];

    cout << "Inserisci una parola: ";
    cin >> word;

    if(isPalindrome(word))
        cout << "Palindroma" << endl;
    else
        cout << "Non palindroma" << endl;

    return 0;
}

bool isPalindrome(char word[]) {
    char stack[MAX];
    int top = -1;
    
    int len = 0;

    while(word[len] != '\0')
        len++;

    for(int i = 0; i < len / 2; i++)
        stack[++top] = word[i];

    int start = (len + 1) / 2;

    for(int i = start; i < len; i++) {
        if(top == -1 || stack[top] != word[i])
            return false;

        top--;
    }

    return top == -1;
}
