#ifndef LZ78_H
#define LZ78_H

char* lz78Comprimir(const char* texto);
char* lz78Descomprimir(const char* texto);
int longitud(const char* str);
int iguales(const char* a, const char* b);
void copiar(char* destino, const char* origen);
void concatenar(char* destino, const char* a, char b);
int buscar(char dic[][100], int tam, const char* palabra);
void procesoCompletoLZ78();
#endif
