#include <iostream>
// per valori random
#include <cstdlib>
#include <ctime>

using namespace std;

struct Collection {
    int* nums;
};

void inizializza(Collection& c);
int massimo(Collection c);
int massimoTotale(Collection* collections, int N);

int main() {
    srand(time(NULL));

    int N = 10;

    Collection* collections = new Collection[N];

    for(int i = 0; i < N; i++) {
        inizializza(collections[i]);
    }

    for(int i = 0; i < N; i++) {
        cout << "Massimo Collection " << i << ": " << massimo(collections[i]) << endl;
    }

    cout << "Massimo globale: " << massimoTotale(collections, N) << endl;

    // Deallocazione
    for(int i = 0; i < N; i++) {
        delete[] collections[i].nums;
    }
    delete[] collections;

    return 0;
}

void inizializza(Collection& c) {
    const int MIN = 0, MAX = 1000;

    c.nums = new int[50];

    for(int i = 0; i < 50; i++) {
        c.nums[i] = rand() % (MAX - MIN + 1) + MIN;
    }
}

int massimo(Collection c) {
    int maxSoFar = c.nums[0];

    for(int i = 1; i < 50; i++) {
        if(c.nums[i] > maxSoFar)
            maxSoFar = c.nums[i];
    }

    return maxSoFar;
}

int massimoTotale(Collection* collections, int N) {
    int maxSoFar = massimo(collections[0]);

    for(int i = 1; i < N; i++) {
        int m = massimo(collections[i]);

        if(m > maxSoFar)
            maxSoFar = m;
    }

    return maxSoFar;
}
