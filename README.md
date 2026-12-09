# Detector de Anagramas

Trabalho Prático 3 da disciplina BCC202 – Estruturas de Dados I (UFOP).

O programa lê um arquivo de texto e encontra as palavras que são anagramas entre si,
usando uma **tabela hash com endereçamento aberto (hashing linear)**.

## Como funciona

1. O texto é pré-processado: letras maiúsculas viram minúsculas e qualquer caractere
   fora de `a-z` (pontuação, acentos, números) é removido.
2. As letras de cada palavra são ordenadas com **Counting Sort**, gerando a chave
   (ex.: `listen` → `eilnst`). Anagramas sempre geram a mesma chave.
3. Cada chave é inserida na tabela hash, e as palavras do grupo ficam guardadas
   em uma **lista encadeada**, na ordem em que aparecem no texto e sem repetição.
4. As chaves com 2 ou mais palavras são ordenadas com **Radix Sort** e impressas
   em ordem alfabética.

## Estrutura do projeto

```
include/
  lista.h          TAD Lista
  tabela_hash.h    TAD Tabela Hash
src/
  lista.c          implementação da lista encadeada
  tabela_hash.c    implementação da tabela hash
  main.c           leitura do arquivo, ordenações e impressão
```

## Como compilar e executar

```bash
gcc -Wall -Iinclude src/*.c -o anagrama
./anagrama texto.txt
```

## Exemplo

Entrada (`texto.txt`):

```
Listen closely: you must be silent. Also, listen to their conversation about conservation.
```

Saída:

```
aceinnoorstv: conversation conservation
eilnst: listen silent
```
