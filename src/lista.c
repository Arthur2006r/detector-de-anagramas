#include "lista.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct celula {
    struct celula *prox;
    Item item;
};

struct lista {
    int n;
    Celula *cabeca;
    Celula *cauda;
};

Lista *lista_inicia() {
    Lista *lista = malloc(sizeof(Lista));
    if(lista) {
       lista->cabeca = malloc(sizeof(Celula));
       if(lista->cabeca) {
           lista->cabeca->prox = NULL;
           lista->cauda = lista->cabeca;

           lista->n = 0;
        } else {
            free(lista);
            lista = NULL;
        }
    }

    return lista;
}

Lista *lista_libera(Lista *lista) {
    if(!lista) return NULL;

    Celula *atual = lista->cabeca;
    Celula *proximo;

    while(atual) {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    free(lista);

    return NULL;
}

bool lista_eh_vazia(Lista *lista) {
   if(!lista || !lista->cabeca) return true;

   return lista->n == 0 || lista->cabeca->prox == NULL;
}

bool lista_insere_fim(Lista *lista, char *palavra) {
    if (!lista) return false;

    Celula *novo = malloc(sizeof(Celula));
    if (!novo) return false;

    strncpy(novo->item.palavra, palavra, MAX_PALAVRA - 1);
    novo->item.palavra[MAX_PALAVRA - 1] = '\0';
    novo->prox = NULL;        

    lista->cauda->prox = novo;  
    lista->cauda = novo;

    lista->n++;
    return true;
}

bool lista_contem(Lista *lista, char *palavra) {
    if (!lista) return false;

    Celula *aux = lista->cabeca->prox;  
    while (aux != NULL) {
        if (strcmp(aux->item.palavra, palavra) == 0)
            return true;
        aux = aux->prox;
    }
    return false;
}

int lista_tamanho(Lista *lista) {
    if (!lista) return 0;
    return lista->n;
}

void lista_imprime(Lista *lista) {
    if (!lista) return;

    Celula *aux = lista->cabeca->prox;   
    while (aux != NULL) {
        printf(" %s", aux->item.palavra);
        aux = aux->prox;
    }
    printf("\n");
}