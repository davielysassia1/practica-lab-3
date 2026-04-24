#include <iostream>
#include "rle.h"
#include "lz78.h"
#include "encriptar.h"

using namespace std;

int main() {
    int opcion;
    string textoStr;

    do {
        cout << "MENU\n";
        cout << "1. RLE\n";
        cout << "2. LZ78\n";
        cout << "3. Encriptacion\n";
        cout << "4. TODO RLE\n";
        cout << "5. TODO LZ78\n";
        cout << "6. Salir\n";
        cin >> opcion;
        cin.ignore();



        switch(opcion) {


        case 1: {
            try {
                cout << "Ingrese texto: ";
                getline(cin, textoStr);

                string comprimido = rleComprimir(textoStr);
                cout << "Comprimido: " << comprimido << endl;

                string original = rleDescomprimir(comprimido);
                cout << "Descomprimido: " << original << endl;

            } catch (const char* e) {
                cout << "Error: " << e << endl;
            }

            break;
        }

        case 2: {
            try {
                cout << "Ingrese texto: ";
                getline(cin, textoStr);

                char texto[1000];
                int i = 0;
                while(textoStr[i] != '\0' && i < 999) {
                    texto[i] = textoStr[i];
                    i++;
                }
                texto[i] = '\0';;

                char* comprimido = lz78Comprimir(texto);
                cout << "Comprimido: " << comprimido << endl;

                char* original = lz78Descomprimir(comprimido);
                cout << "Descomprimido: " << original << endl;

                delete[] comprimido;
                delete[] original;

            } catch (const char* e) {
                cout << "Error: " << e << endl;
            }

            break;
        }


        case 3: {
            try {

                char texto[100];
                char encriptado[100];
                char desencriptado[100];

                int n;
                int k;
                int len;

                cout << "Ingrese texto: ";
                cin.getline(texto, 100);

                cout << "Ingrese numero de rotaciones: ";
                cin >> n;

                cout << "Ingrese clave: ";
                cin >> k;
                cin.ignore();

                unsigned char K = (unsigned char)k;

                encriptar(texto, encriptado, n, K, len);
                desencriptar(encriptado, desencriptado, n, K, len);

                cout << "RESULTADOS" << endl;
                cout << "Original:     " << texto << endl;

                cout << "Encriptado:   ";
                for(int i = 0; i < len; i++) {
                    cout << (int)(unsigned char)encriptado[i] << " ";
                }
                cout << endl;

                cout << "Desencriptado:" << desencriptado << endl;

            } catch(const char* e) {
                cout << "Error: " << e << endl;
            }

            break;
        }

        case 4:
            try {
                procesoCompletoRLE();
            } catch(const char* e) {
                cout << "Error: " << e << endl;
            }
            break;

        case 5:
            try {
                procesoCompletoLZ78();
            } catch(const char* e) {
                cout << "Error: " << e << endl;
            }
            break;

        default:
            cout << "Opcion invalida\n";
        }

    } while(opcion != 4);

    return 0;
}
