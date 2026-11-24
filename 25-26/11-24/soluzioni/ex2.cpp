#include <iostream>
#include <cstring>
using namespace std;

using namespace std;

struct Prodotto {
    char nome[50];
    float prezzo[7];
};

void print(Prodotto p);
float prezzo_medio(Prodotto p);
void sconto(Prodotto &p, int s);
void compare(Prodotto p1, Prodotto p2, bool risultato[]);

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage: ./a.out <nome_prodotto_1> <nome_prodotto_2>" << endl;
        return 1;
    }

    Prodotto p1, p2;

    strcpy(p1.nome, argv[1]);
    strcpy(p2.nome, argv[2]);

    cout << "Inserisci i prezzi di " << p1.nome << ": " << endl;

    for (int i = 0; i < 7; i++) {
        cin >> p1.prezzo[i];
    }

    cout << "Inserisci i prezzi di " << p2.nome << ": " << endl;

    for (int i = 0; i < 7; i++) {
        cin >> p2.prezzo[i];
    }

    cout << "Primo articolo" << endl;

    print(p1);

    cout << "Prezzo medio: " << prezzo_medio(p1) << endl;

    int s;
    cout << "Inserisci lo sconto percentuale: ";
    cin >> s;

    sconto(p1, s);

    cout << "Prezzi dopo lo sconto:" << endl;
    print(p1);

    cout << "Secondo articolo" << endl;

    print(p2);

    cout << "Prezzo medio: " << prezzo_medio(p2) << endl;

    cout << "Inserisci lo sconto percentuale: ";
    cin >> s;

    sconto(p2, s);

    cout << "Prezzi dopo lo sconto:" << endl;
    print(p2);

    bool risultato[7];
    compare(p1, p2, risultato);

    cout << "Confronto dei prezzi: ";
    for(int i = 0; i < 7; i++) {
        cout << risultato[i] << "\t";
    }

    cout << endl;

    return 0;
}

void print(Prodotto p) {
    const char* giorni[] = {
        "Lunedi",
        "Martedi",
        "Mercoledi",
        "Giovedi",
        "Venerdi",
        "Sabato",
        "Domenica"
    };

    cout << "Prodotto: " << p.nome << endl;
    cout << "Prezzi ultima settimana:" << endl;

    for(int i = 0; i < 7; i++) {
        cout << giorni[i] << ": " << p.prezzo[i] << endl;
    }

    cout << endl;
}

float prezzo_medio(Prodotto p) {
    float somma = 0;

    for(int i = 0; i < 7; i++) {
        somma += p.prezzo[i];
    }

    return somma / 7;
}

void sconto(Prodotto &p, int s) {
    for(int i = 0; i < 7; i++) {
        p.prezzo[i] *= (1 - s / 100.0);
    }
}

void compare(Prodotto p1, Prodotto p2, bool risultato[]) {
    for(int i = 0; i < 7; i++) {
        if(p1.prezzo[i] < p2.prezzo[i])
            risultato[i] = true;
        else
            risultato[i] = false;
    }
}
