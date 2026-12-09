#include "tabela_hash.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int letra_na_posicao(char *s, int tam, int d);
static void radix_sort(char **v, int n);
static void counting_sort(char *palavra);
static int le_palavra(FILE *arq, char *palavra);

int main(int argc, char *argv[]) {
    FILE *arq = fopen(argv[1], "r");
    if (!arq) {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }

    char palavra[MAX_PALAVRA];
    char chave[MAX_PALAVRA];

    // conta as palavras para saber o tamanho da tabela
    int qtd_palavras = 0;
    while (le_palavra(arq, palavra))
        qtd_palavras++;

    // tamanho maior que o número de palavras (M > N), como no endereçamento aberto
    TabelaHash *t = hash_cria(2 * qtd_palavras + 1);
    if (!t) {
        fclose(arq);
        return 1;
    }

    rewind(arq); // volta ao inicio do arquivo

    // volta ao inicio e insere cada palavra no grupo da sua chave
    while (le_palavra(arq, palavra)) {
        strcpy(chave, palavra);
        counting_sort(chave); // ordena a chave para que anagramas fiquem iguais
        hash_insere(t, chave, palavra);
    }

    fclose(arq);

    // pega as chaves com 2+ anagramas, ordena e imprime
    int qtd;
    char **chaves = hash_coleta_chaves(t, &qtd);
    if (chaves) {
        radix_sort(chaves, qtd);

        for (int i = 0; i < qtd; i++)
            hash_imprime_slot(t, chaves[i]);

        free(chaves);
    }

    hash_libera(t);
    
    return 0;
}

/**
 * Ordena as letras de uma palavra (só 'a' a 'z') em ordem alfabetica
 */
static void counting_sort(char *palavra) {
    int cont[26] = {0};

    for (int i = 0; palavra[i] != '\0'; i++)
        cont[palavra[i] - 'a']++;

    int pos = 0;
    for (int letra = 0; letra < 26; letra++) {
        for (int k = 0; k < cont[letra]; k++)
            palavra[pos++] = (char) 'a' + letra;
    }
    palavra[pos] = '\0';
}

/**
 * Devolve o dígito da string na posição d: 0 se a string jah acabou, ou 1 a 26 para as letras 'a' a 'z'
 */
static int letra_na_posicao(char *s, int tam, int d) {
    if (d >= tam) return 0;

    return s[d] - 'a' + 1;
}

/**
 * Radix Sort: ordena da ultima posicao da string até a primeira
 */
static void radix_sort(char **v, int n) {
    if (n <= 1) return;

    int *tam = malloc(n * sizeof(int)); // tamanho de cada string
    int *tam_aux = malloc(n * sizeof(int));
    char **aux = malloc(n * sizeof(char *));

    if (!tam || !tam_aux || !aux) { // nao alocou corretamente
        free(tam);
        free(tam_aux);
        free(aux);

        return;
    }

    int max = 0;
    for (int i = 0; i < n; i++) {
        tam[i] = strlen(v[i]);

        if (tam[i] > max) 
            max = tam[i];
    }

    for (int d = max - 1; d >= 0; d--) {
        int cont[27] = {0};

        // conta quantas strings tem cada letra na posicao d
        for (int i = 0; i < n; i++)
            cont[letra_na_posicao(v[i], tam[i], d)]++;

        // diz onde termina cada letra no vetor ordenado
        for (int k = 1; k < 27; k++)
            cont[k] += cont[k - 1];

        // de tras para frente para manter a ordenacao estavel
        for (int i = n - 1; i >= 0; i--) {
            int c = letra_na_posicao(v[i], tam[i], d);
            int pos = --cont[c];

            aux[pos] = v[i];
            tam_aux[pos] = tam[i];
        }

        for (int i = 0; i < n; i++) {
            v[i] = aux[i];
            tam[i] = tam_aux[i];
        }
    }

    free(tam);
    free(tam_aux);
    free(aux);
}

/**
 * le a proxima palavra do arquivo: letras maiúsculas viram minúsculas, espaços separam as palavras
 * e qualquer outro caractere (pontuação, acentos, números) é removido
 */
static int le_palavra(FILE *arq, char *palavra) {
    int c;
    int tam = 0;

    while ((c = fgetc(arq)) != EOF) {
        if (isspace(c)) {
            if (tam > 0) break; // fim da palavra

            continue; // ainda nao começou nenhuma palavra
        }

        if (c >= 'A' && c <= 'Z')
            c = tolower(c); // maiuscula para minuscula

        if (c >= 'a' && c <= 'z' && tam < MAX_PALAVRA - 1)
            palavra[tam++] = c; 
    }

    palavra[tam] = '\0';

    return tam > 0;
}