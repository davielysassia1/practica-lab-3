#include "encriptar.h"

unsigned char rotarIzquierda(unsigned char c, int n) {
    n = n % 8;
    return (c << n) | (c >> (8 - n));
}

unsigned char rotarDerecha(unsigned char c, int n) {
    n = n % 8;
    return (c >> n) | (c << (8 - n));
}

void encriptar(char texto[], char salida[], int n, unsigned char K, int &len) {
    if(n <= 0 || n >= 8) throw "Rotacion invalida";

    len = 0;

    for (int i = 0; texto[i] != '\0'; i++) {
        unsigned char r = rotarIzquierda((unsigned char)texto[i], n);
        salida[i] = r ^ K;
        len++;
    }
}

void desencriptar(char entrada[], char salida[], int n, unsigned char K, int len) {
    if(n <= 0 || n >= 8) throw "Rotacion invalida";

    for (int i = 0; i < len; i++) {
        unsigned char x = entrada[i] ^ K;
        salida[i] = rotarDerecha(x, n);
    }

    salida[len] = '\0';
}
