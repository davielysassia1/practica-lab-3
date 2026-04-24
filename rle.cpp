#include "rle.h"
#include <iostream>
#include "archivo.h"
#include "encriptar.h"
string rleComprimir(string texto) {

    if(texto.empty()) {
        throw "Texto vacio en RLE";
    }

    for(char c : texto) {
        if(isdigit(c)) {
            throw "RLE no permite numeros en el texto";
        }
    }

    string resultado = "";
    int contador = 1;

    for(int i = 0; i < texto.length(); i++) {
        if(i + 1 < texto.length() && texto[i] == texto[i+1]) {
            contador++;
        } else {
            resultado += to_string(contador) + texto[i];
            contador = 1;
        }
    }

    return resultado;
}

string rleDescomprimir(string texto) {

    if(texto.empty()) {
        throw "Texto comprimido vacio en RLE";
    }

    string resultado = "";
    int i = 0;

    while(i < texto.length()) {

        if(!isdigit(texto[i])) {
            throw "Formato invalido en RLE";
        }

        int numero = 0;


        while(i < texto.length() && isdigit(texto[i])) {
            numero = numero * 10 + (texto[i] - '0');
            i++;
        }

        if(i >= texto.length()) {
            throw "Falta caracter en RLE";
        }

        char letra = texto[i];
        i++;

        for(int j = 0; j < numero; j++) {
            resultado += letra;
        }
    }

    return resultado;
}
void procesoCompletoRLE() {
    char nombre[100];
    char texto[1000];

    cout << "Archivo de entrada: ";
    cin.getline(nombre, 100);

    leerArchivo(nombre, texto);

    string textoStr = texto;
    string comp = rleComprimir(textoStr);
    cout << "Archivo comprimido: " << comp << endl;

    int n, k, len;
    char enc[2000], dec[2000];

    cout << "Rotaciones: ";
    cin >> n;

    cout << "Clave: ";
    cin >> k;
    cin.ignore();

    if(k < 0 || k > 255) throw "Clave invalida";

    encriptar((char*)comp.c_str(), enc, n, (unsigned char)k, len);

    cout << "Archivo encriptado: ";
    for(int i = 0; i < len; i++) {
        cout << (int)(unsigned char)enc[i] << " ";
    }
    cout << endl;

    desencriptar(enc, dec, n, (unsigned char)k, len);
    cout << "Archivo desencriptado: " << dec << endl;

    string final = rleDescomprimir(dec);
    cout << "Archivo descomprimido: " << final << endl;

    if(final == textoStr)
        cout << "Verificacion OK\n";
    else
        cout << "ERROR\n";

    escribirArchivo("salida_rle.txt", final.c_str());
}
