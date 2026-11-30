#include <iostream>
#include <fstream>

using namespace std;

struct Querystring {
    char* arg[32];
    char* val[32];
};

struct URL {
    char *protocol, *host, *port, *path;
    Querystring qs;
};

char* copia(const char*, int, int);
void parse(URL&, const char*);
void printURL(const URL&);
void deallocaURL(URL&);

int main() {
    ifstream file("URL.txt");

    if(!file) {
        cout << "Errore apertura file" << endl;
        return 1;
    }

    char line[256];
    int i = 0;
    char c;

    while(file.get(c)) {
        if(c == '\n') {
            line[i] = '\0';

            URL url{};
            parse(url, line);
            printURL(url);
            deallocaURL(url);

            cout << endl;

            i = 0;
        }
        else if(i < 255) {
            line[i++] = c;
        }
    }

    file.close();

    return 0;
}

char* copia(const char* s, int inizio, int fine) {
    int len = fine - inizio;

    char* risultato = new char[len + 1];

    for(int i = 0; i < len; i++)
        risultato[i] = s[inizio + i];

    risultato[len] = '\0';

    return risultato;
}

void parse(URL& url, const char* s) {
    int i = 0;
    int start;

    // Protocol
    start = 0;

    while(s[i] != '\0' && s[i] != ':')
        i++;

    url.protocol = copia(s, start, i);
    i += 3; // Salta ://

    // Host
    start = i;

    while(s[i] != '\0' 
        && s[i] != ':' // port
        && s[i] != '/' // no port, path
        && s[i] != '?' // no port, no path, querystring
    )
        i++;

    url.host = copia(s, start, i);

    // Port
    if(s[i] == ':') {
        i++; // Salta :
        start = i;

        while(s[i] != '\0'
            && s[i] != '/' // path
            && s[i] != '?' // no path, querystring
        )
            i++;

        url.port = copia(s, start, i);
    }

    // Path
    if(s[i] == '/') {
        i++; // Salta /
        start = i;

        while (s[i] != '\0' && s[i] != '?')
            i++;

        url.path = copia(s, start, i);
    }

    // Queystring   
    if(s[i] == '?') {
        i++; // salta ?

        int count = 0;

        while(s[i] != '\0' && count < 32) {
            start = i;

            while(s[i] != '\0' && s[i] != '=')
                i++;

            url.qs.arg[count] = copia(s, start, i);

            i++; // Salta =
            start = i;

            while(s[i] != '\0' && s[i] != '&')
                i++;

            url.qs.val[count++] = copia(s, start, i); // incrementa counter dopo

            if(s[i] == '&') // salta eventuale &, altrimenti è \0, non saltabile per poter uscire dal while
                i++;
        }
    }
}

void printURL(const URL& url) {
    cout << "protocol: " << url.protocol << endl;
    cout << "host: " << url.host << endl;
    if(url.port)
        cout << "port: " << url.port << endl;
    if(url.path)
        cout << "path: " << url.path << endl;

    for(int i = 0; i < 32 && url.qs.arg[i] != nullptr; i++) {
        cout << url.qs.arg[i] << ": " << url.qs.val[i] << endl;
    }
}

void deallocaURL(URL& url) {
    delete[] url.protocol;
    delete[] url.host;
    delete[] url.port;
    delete[] url.path;

    for(int i = 0; i < 32; i++) {
        delete[] url.qs.arg[i];
        delete[] url.qs.val[i];
    }

    url = {};
}
