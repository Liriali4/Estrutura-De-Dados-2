#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tad.h"

// =================================== HASH TABLE ===============================================

Hash* criarHash(int tamanho) {
	int i;
    Hash* h = (Hash*) malloc(sizeof(Hash));
    h->tamanho = tamanho;
    h->table = (int*) malloc(tamanho * sizeof(int));
    for (i = 0; i < tamanho; i++)
        h->table[i] = -1; // -1 significa slot vazio
    return h;
}

int hashFuncao(Hash* h, int val) {
    return val % h->tamanho;
}

int sondagemLinear(Hash* h, int val) {
    int index = hashFuncao(h, val);
    int i = 0;
    while (i < h->tamanho) {
        int novoIndex = (index + i) % h->tamanho;
        if (h->table[novoIndex] == -1)
            return novoIndex;
        i++;
    }
    return -1; // Tabela cheia
}

void inserirHash(Hash* h, int val) {
    int index = hashFuncao(h, val);
    if (h->table[index] == -1) {
        h->table[index] = val;
    } else {
        int novoIndex = sondagemLinear(h, val);
        if (novoIndex == -1)
            printf("Tabela cheia\n");
        else
            h->table[novoIndex] = val;
    }
}

void imprimirHash(Hash* h) {
	int i;
    for (i = 0; i < h->tamanho; i++)
        printf("%d -> %d\n", i, h->table[i]);
}

void removerHash(Hash* h, int val) {
    int i;
	for (i = 0; i < h->tamanho; i++) {
        if (h->table[i] == val) {
            h->table[i] = -1;
            printf("Valor %d removido\n", val);
            return;
        }
    }
    printf("Valor %d nao encontrado\n", val);
}

void pesquisarHash(Hash* h, int val) {
	int i;
    for (i = 0; i < h->tamanho; i++) {
        if (h->table[i] == val) {
            printf("Valor %d encontrado\n", val);
            return;
        }
    }
    printf("Valor %d nao encontrado\n", val);
}


// ======================================= TRIE TST ===============================================

NoTST* criarNo(char caractere) {
    NoTST* no = (NoTST*)malloc(sizeof(NoTST));
    no->caractere = caractere;
    no->fimDePalavra = 0;
    no->esq = no->meio = no->dir = NULL;
    return no;
}

NoTST* inserirTST(NoTST* raiz, const char *palavra) {
    if (!palavra || *palavra == '\0') return raiz;

    if (!raiz)
        raiz = criarNo(*palavra);

    if (*palavra < raiz->caractere)
        raiz->esq = inserirTST(raiz->esq, palavra);
    else if (*palavra > raiz->caractere)
        raiz->dir = inserirTST(raiz->dir, palavra);
    else {
        if (*(palavra + 1))
            raiz->meio = inserirTST(raiz->meio, palavra + 1);
        else
            raiz->fimDePalavra = 1;
    }
    return raiz;
}

void imprimirTST(NoTST* raiz, char* buffer, int profundidade) {
    if (!raiz) return;
    imprimirTST(raiz->esq, buffer, profundidade);
    buffer[profundidade] = raiz->caractere;
    if (raiz->fimDePalavra) {
        buffer[profundidade + 1] = '\0';
        printf(" - %s\n", buffer);
    }
    imprimirTST(raiz->meio, buffer, profundidade + 1);
    imprimirTST(raiz->dir, buffer, profundidade);
}

int pesquisarTST(NoTST* raiz, const char* palavra) {
    if (!raiz || !palavra || *palavra == '\0') return 0;
    if (*palavra < raiz->caractere)
        return pesquisarTST(raiz->esq, palavra);
    else if (*palavra > raiz->caractere)
        return pesquisarTST(raiz->dir, palavra);
    else {
        if (*(palavra + 1) == '\0')
            return raiz->fimDePalavra;
        return pesquisarTST(raiz->meio, palavra + 1);
    }
}

NoTST* removerTST(NoTST* raiz, char *palavra) {
    if (!raiz || !palavra || *palavra == '\0') return raiz;

    if (*palavra < raiz->caractere) {
        raiz->esq = removerTST(raiz->esq, palavra);
    } else if (*palavra > raiz->caractere) {
        raiz->dir = removerTST(raiz->dir, palavra);
    } else {
        if (*(palavra + 1))
            raiz->meio = removerTST(raiz->meio, palavra + 1);
        else
            raiz->fimDePalavra = 0;
    }

    if (raiz->fimDePalavra == 0 && !raiz->esq && !raiz->meio && !raiz->dir) {
        free(raiz);
        return NULL;
    }

    return raiz;
}

