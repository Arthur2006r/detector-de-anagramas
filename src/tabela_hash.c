#include "tabela_hash.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct slot {
    char *chave;
    Lista *anagramas;
};

struct tabela_hash {
    Slot *slots;     
    int n;
};

/**
 * Converte a chave em número e faz % n
 * para obter um índice entre 0 e n - 1.
 */
static unsigned long hash(char *chave, int n) {
    unsigned long h = 0;

    for (int i = 0; chave[i] != '\0'; i++)
        h = h * 31 + (chave[i] - 'a' + 1); // transforma a string (por meio dos caracteres) em numero

    return h % n;
}

/**
 * Retorna a posição da chave ou o primeiro slot vazio.
 * Em caso de colisão, tenta a próxima posição. Retorna -1 se a tabela estiver cheia.
 */
static int procura_posicao(TabelaHash *t, char *chave) {
    int ini = hash(chave, t->n);

    for (int j = 0; j < t->n; j++) {
        int pos = (ini + j) % t->n;
        if (t->slots[pos].chave == NULL)            
            return pos;

        if (strcmp(t->slots[pos].chave, chave) == 0)
            return pos;
    }
    return -1;
}

TabelaHash *hash_cria(int n) {
    TabelaHash *t = malloc(sizeof(TabelaHash));
    if (!t) return NULL;

    t->slots = calloc(n, sizeof(Slot));  
    if (!t->slots) { 
        free(t); 
        return NULL; 
    }

    t->n = n;

    return t;
}

void hash_libera(TabelaHash *t) {
    if (!t) return;

    for (int i = 0; i < t->n; i++) {
        if (t->slots[i].chave != NULL) {
            free(t->slots[i].chave);
            lista_libera(t->slots[i].anagramas);
        }
    }

    free(t->slots);
    free(t);
}

/**
 * Insere a palavra no grupo de anagramas da chave.
 */
bool hash_insere(TabelaHash *t, char *chave, char *palavra) {
    int pos = procura_posicao(t, chave);
    if (pos == -1) return false;

    Slot *s = &t->slots[pos];

    if (s->chave == NULL) {
        s->chave = malloc(strlen(chave) + 1); // aloca memória para a chave baseado no tamanho da string
        if (!s->chave) return false;

        strcpy(s->chave, chave);
        s->anagramas = lista_inicia();
    }

    if (!lista_contem(s->anagramas, palavra))
        return lista_insere_fim(s->anagramas, palavra);

    return true;
}

/**
 * Devolve um vetor com as chaves dos grupos que têm 2+ palavras
 */
char **hash_coleta_chaves(TabelaHash *t, int *qtd) {
    char **chaves = malloc(t->n * sizeof(char *));
    if (!chaves) return NULL;

    *qtd = 0;

    for (int i = 0; i < t->n; i++)
        if (t->slots[i].chave != NULL && lista_tamanho(t->slots[i].anagramas) >= 2)
            chaves[(*qtd)++] = t->slots[i].chave;

    return chaves;
}

void hash_imprime_slot(TabelaHash *t, char *chave) {
    int pos = procura_posicao(t, chave);
    if (pos == -1 || t->slots[pos].chave == NULL) return;

    printf("%s:", chave);
    lista_imprime(t->slots[pos].anagramas);  
}