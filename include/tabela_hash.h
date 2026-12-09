#ifndef TABELA_HASH_H
#define TABELA_HASH_H

#include "lista.h"

#define MAX_TABELA_HASH 100

typedef struct slot Slot;
typedef struct tabela_hash TabelaHash;

TabelaHash *hash_cria(int n);
void hash_libera(TabelaHash *t);

bool hash_insere(TabelaHash *t, char *chave, char *palavra);
char **hash_coleta_chaves(TabelaHash *t, int *qtd);

void hash_imprime_slot(TabelaHash *t, char *chave);

#endif // TABELA_HASH_H