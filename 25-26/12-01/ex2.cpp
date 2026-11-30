#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

struct Cerchio {
    float x, y, r;
};

bool intersecano(Cerchio, Cerchio);

int main() {
    Cerchio cerchi[128];
    int N = 0;

    ifstream file("cerchi.txt");

    if(!file) {
        cout << "Errore apertura file" << endl;
        return 1;
    }

    while(N < 128 &&
           file >> cerchi[N].x >> cerchi[N].y >> cerchi[N].r) {
        N++;
    }

    file.close();

    bool intersecato[128] = {false};

    // RIcerca intersezioni
    for(int i = 0; i < N; i++) {
        for(int j = i + 1; j < N; j++) {
            if(intersecano(cerchi[i], cerchi[j])) {
                intersecato[i] = true;
                intersecato[j] = true;
            }
        }
    }

    // Conteggio dei cerchi distinti
    int count = 0;

    for(int i = 0; i < N; i++) {
        if(intersecato[i])
            count++;
    }

    cout << "Numero di cerchi che si intersecano: " << count << endl;

    return 0;
}

bool intersecano(Cerchio c1, Cerchio c2) {
    float dx = c1.x - c2.x; // distanza tra ascisse dei centri
    float dy = c1.y - c2.y; // distanza tra ordinate dei centri

    float d = sqrt(dx*dx + dy*dy); // distanza tra i centri

    float somma = c1.r + c2.r; // somma raggi
    float diff = abs(c1.r - c2.r); // differenza raggi

    // due cerchi intersecano se:
    // - la distanza tra i centri è minore della somma dei raggi (uguaglianza è il caso in cui sono tangenti esterni)
    // - la distanza tra i centri è maggio della differenza dei raggi (uguaglianza è il caso in cui sono tangenti interni)
    return d <= somma && d >= diff;
}
