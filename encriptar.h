#ifndef ENCRIPTAR_H
#define ENCRIPTAR_H

unsigned char rotarIzquierda(unsigned char c, int n);
unsigned char rotarDerecha(unsigned char c, int n);
void encriptar(char texto[], char salida[], int n, unsigned char K, int &len);
void desencriptar(char entrada[], char salida[], int n, unsigned char K, int len);

#endif
