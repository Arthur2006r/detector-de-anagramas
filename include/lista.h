#ifndef LISTA_H
#define LISTA_H

#include <stdbool.h>

#define MAX_PALAVRA 1000

typedef struct item {
    char palavra[MAX_PALAVRA];
} Item;

typedef struct celula Celula;
typedef struct lista Lista;

Lista *lista_inicia();
Lista *lista_libera(Lista *lista);

bool lista_eh_vazia(Lista *lista);

bool lista_insere_fim(Lista *lista, char *palavra);

bool lista_contem(Lista *lista, char *palavra);
int lista_tamanho(Lista *lista);

void lista_imprime(Lista *lista);

#endif // LISTA_H