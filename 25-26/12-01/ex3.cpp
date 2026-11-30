#include <iostream>
#include <fstream>

using namespace std;

const int MAX = 128;

struct Rettangolo {
    float x1, y1, x2, y2;
};

bool intersecano(Rettangolo, Rettangolo);

int main() {
    Rettangolo rettangoli[MAX];
    int N = 0;

    ifstream file("rettangoli.txt");

    if(!file) {
        cout << "Errore apertura file" << endl;
        return 1;
    }

    Rettangolo r;

    while(N < 128 && file >> rettangoli[N].x1 >> rettangoli[N].y1 >> rettangoli[N].x2 >> rettangoli[N].y2) {
        N++;
    }

    file.close();

    bool intersecato[N] = {false};

    // Ricerca intersezioni
    for(int i = 0; i < N; i++) {
        for(int j = i + 1; j < N; j++) {
            if(intersecano(rettangoli[i], rettangoli[j])) {
                intersecato[i] = true;
                intersecato[j] = true;
            }
        }
    }

    int count = 0;

    // conteggio rettangoli distinti
    for(int i = 0; i < N; i++) {
        if(intersecato[i])
            count++;
    }

    cout << "Numero di rettangoli che si intersecano: " << count << endl;

    return 0;
}

bool intersecano(Rettangolo a, Rettangolo b) {
    // non intersecano se uno è completamente a destra/a sinistra/sopra/sotto l'altro
    return !(a.x2 < b.x1 || b.x2 < a.x1 || a.y2 < b.y1 || b.y2 < a.y1);
}
