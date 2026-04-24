#include <fstream>
#include "archivo.h"
using namespace std;

void leerArchivo(const char* nombre, char texto[]) {
    ifstream file(nombre);

    if(!file) {
        throw "No se pudo abrir archivo";
    }

    int i = 0;
    char c;

    while(file.get(c)) {
        texto[i++] = c;
    }

    texto[i] = '\0';
    file.close();
}

void escribirArchivo(const char* nombre, const char texto[]) {
    ofstream file(nombre);

    if(!file) {
        throw "No se pudo escribir archivo";
    }

    file << texto;
    file.close();
}
