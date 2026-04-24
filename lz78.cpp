#include "lz78.h"
#include"archivo.h"
#include <iostream>
#include "encriptar.h"
using namespace std;

int longitudcadena(const char* str) {
    int i = 0;
    while(str[i] != '\0') i++;
    return i;
}

// comparar strings
int iguales(const char* a, const char* b) {
    int i = 0;
    while(a[i] != '\0' && b[i] != '\0') {
        if(a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == b[i];
}

void copiar(char* destino, const char* origen) {
    int i = 0;
    while(origen[i] != '\0') {
        destino[i] = origen[i];
        i++;
    }
    destino[i] = '\0';
}

void concatenar(char* destino, const char* a, char b) {
    int i = 0;
    while(a[i] != '\0') {
        destino[i] = a[i];
        i++;
    }
    destino[i++] = b;
    destino[i] = '\0';
}


int buscar(char dic[][100], int tam, const char* palabra) {
    for(int i = 0; i < tam; i++) {
        if(iguales(dic[i], palabra)) {
            return i + 1;
        }
    }
    return 0;
}

char* lz78Comprimir(const char* texto) {
    if(texto == nullptr || texto[0] == '\0') {
        throw "Texto invalido en LZ78";
    }

    char dic[1000][100];
    int tamDic = 0;

    char actual[100] = "";
    char combinado[100];

    char* resultado = new char[2000];
    int k = 0;

    int n = longitudcadena(texto);

    for(int i = 0; i < n; i++) {

        concatenar(combinado, actual, texto[i]);

        int indice = buscar(dic, tamDic, combinado);

        if(indice != 0) {
            copiar(actual, combinado);
        } else {
            int Prefijo = buscar(dic, tamDic, actual);
            int temp = Prefijo;
            char num[10];
            int p = 0;

            if(temp == 0) {
                num[p++] = '0';
            } else {
                while(temp > 0) {
                    num[p++] = (temp % 10) + '0';
                    temp /= 10;
                }
            }

            // invertir número
            for(int j = p - 1; j >= 0; j--) {
                resultado[k++] = num[j];
            }

            resultado[k++] = ',';
            resultado[k++] = texto[i];
            resultado[k++] = ' ';

            copiar(dic[tamDic++], combinado);
            actual[0] = '\0';
        }
    }


    resultado[k] = '\0';
    return resultado;
}

char* lz78Descomprimir(const char* texto) {

    if(texto == nullptr || texto[0] == '\0') {
        throw "Texto invalido en descompresion LZ78";
    }

    char dic[1000][100];
    int tamDic = 0;

    char* resultado = new char[2000];
    int k = 0;

    int i = 0;

    while(texto[i] != '\0') {

        int indice = 0;

        while(texto[i] >= '0' && texto[i] <= '9') {
            indice = indice * 10 + (texto[i] - '0');
            i++;
        }

        i++;

        if(texto[i] == '\0') {
            throw "Formato incompleto en LZ78";
        }

        char letra = texto[i++];
        i++;

        char frase[100];

        if(indice == 0) {
            frase[0] = letra;
            frase[1] = '\0';
        } else {
            copiar(frase, dic[indice - 1]);
            int len = longitudcadena(frase);
            frase[len] = letra;
            frase[len + 1] = '\0';
        }

        int j = 0;
        while(frase[j] != '\0') {
            resultado[k++] = frase[j++];
        }

        copiar(dic[tamDic++], frase);
    }

    resultado[k] = '\0';
    return resultado;
}
void procesoCompletoLZ78() {
    char nombre[100];
    char texto[1000];

    cout << "Archivo de entrada: ";
    cin.getline(nombre, 100);

    leerArchivo(nombre, texto);

    char* comp = lz78Comprimir(texto);
    cout << "Archivo comprimido: " << comp << endl;

    int n, k, len;
    char enc[2000], dec[2000];

    cout << "Rotaciones: ";
    cin >> n;

    cout << "Clave: ";
    cin >> k;
    cin.ignore();

    if(k < 0 || k > 255) throw "Clave invalida";

    encriptar(comp, enc, n, (unsigned char)k, len);

    cout << "Archivo encriptado: ";
    for(int i = 0; i < len; i++) {
        cout << (int)(unsigned char)enc[i] << " ";
    }
    cout << endl;

    desencriptar(enc, dec, n, (unsigned char)k, len);
    cout << "Archivo desencriptado: " << dec << endl;

    char* final = lz78Descomprimir(dec);
    cout << "Archivo descomprimido: " << final << endl;

    if(iguales(texto, final))
        cout << "Verificacion OK\n";
    else
        cout << "ERROR\n";

    escribirArchivo("salida_lz78.txt", final);


    delete[] comp;
    delete[] final;
}
