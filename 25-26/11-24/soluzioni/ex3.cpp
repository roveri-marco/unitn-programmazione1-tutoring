#include <iostream>
using namespace std;

/*
0 = cuori
1 = fiori
2 = picche
3 = quadri

1 = asso (A)
2-10
11 = jack (J)
12 = donna (Q)
13 = re (K)
*/

struct Carta {
    int seme;
    int valore;
};

struct Mazzo {
    int count = 0;
    Carta** carte;
};

void aggiungiCarta(Mazzo& m, int seme, int valore);
void stampaMazzo(const Mazzo& m);
void togliCarta(Mazzo& m);

int main() {
    Mazzo m;
    m.carte = new Carta*[52];

    // Riempimento mazzo con ogni carta
    for(int seme = 0; seme < 4; seme++) {
        for(int valore = 0; valore < 13; valore++) {
            aggiungiCarta(m, seme, valore);
        }
    }

    cout << "Mazzo completo:" << endl;
    stampaMazzo(m);

    togliCarta(m);
    togliCarta(m);

    cout << "\nMazzo dopo aver rimosso due carte:" << endl;
    stampaMazzo(m);

    // Deallocazione
    while(m.count > 0) {
        togliCarta(m);
    }
    delete[] m.carte;

    return 0;
}

void aggiungiCarta(Mazzo& m, int seme, int valore) {
    if(m.count >= 52)
        return;

    Carta* c = new Carta;
    c->seme = seme;
    c->valore = valore;

    m.carte[m.count++] = c;
}

void stampaMazzo(const Mazzo& m) {
    const char* semi[] = {
        "C",
        "F", 
        "P",
        "Q" 
    };

    const char* valori[] = {
        "A",
        "2",
        "3",
        "4",
        "5",
        "6",
        "7",
        "8",
        "9",
        "10",
        "J",
        "Q",
        "K"
    };

    for(int i = 0; i < m.count; i++) {
        cout << valori[m.carte[i]->valore] << semi[m.carte[i]->seme] << endl;
    }
}

void togliCarta(Mazzo& m) {
    if(m.count <= 0)
        return;
    
    Carta* c = m.carte[--m.count];

    delete c;
}
