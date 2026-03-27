// trie.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trie.h"


TrieNode* criarNo() {
    TrieNode *no = (TrieNode *)malloc(sizeof(TrieNode));
    if (no != NULL) {
    	int i;
        for (i = 0; i < MAX_CHILDREN; i++) no->filhos[i] = NULL;
        no->palavra = NULL;
    }
    return no;
}


void inserirPalavra(TrieNode *raiz, const char *sequencia, const char *palavra) {
    TrieNode *atual = raiz;
	int i;
    for (i = 0; sequencia[i] != '\0'; i++) {
        int indice = sequencia[i] - '0';

        if (atual->filhos[indice] == NULL)
            atual->filhos[indice] = criarNo();

        atual = atual->filhos[indice];
    }

    if (atual->palavra == NULL) {
        atual->palavra = strdup(palavra);
        printf("Palavra [%s] inserida com sucesso!\n", palavra);
    } else {
        // Ramifica usando filhos[0]
        if (atual->filhos[0] == NULL) {
            atual->filhos[0] = criarNo();
        }
        inserirPalavra(atual->filhos[0], "", palavra);  // já percorremos a sequência
    }
}


void procurarPalavraInterna(TrieNode *raiz, char *sequenciaAtual, int profundidade, const char *palavraBuscada, int *encontrou) {
    if (raiz == NULL) return;
	
	// Se existe uma palavra neste nó, imprime
    if (raiz->palavra != NULL && strcmp(raiz->palavra, palavraBuscada) == 0) {
        sequenciaAtual[profundidade] = '\0';
        printf("Palavra encontrada: %s - %s\n", palavraBuscada, sequenciaAtual);
        *encontrou = 1;
    }
	int i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        if (raiz->filhos[i] != NULL) {
            sequenciaAtual[profundidade] = i + '0';
            procurarPalavraInterna(raiz->filhos[i], sequenciaAtual, profundidade + 1, palavraBuscada, encontrou);
        }
    }
}

void procurarPalavra(TrieNode *raiz, const char *palavra) {
    char sequenciaTemp[100];
    int encontrou = 0;

    procurarPalavraInterna(raiz, sequenciaTemp, 0, palavra, &encontrou);

    if (encontrou == 0) {
        printf("A palavra [%s] nao foi encontrada na Trie.\n", palavra);
    }
}


int removerPalavraInterna(TrieNode *raiz, const char *sequencia, int pos, const char *palavra) {
    if (raiz == NULL) return 0;

    // Chegamos ao final da sequência
    if (sequencia[pos] == '\0') {       		// Verifica se chegamos ao final da sequência, onde a palavra está armazenada.
        if (raiz->palavra != NULL && strcmp(raiz->palavra, palavra) == 0) {
            free(raiz->palavra);
            raiz->palavra = NULL;
            printf("Palavra [%s] removida com sucesso!\n", palavra);
            // Verifica se pode apagar esse nó
            int i;
            for (i = 0; i < MAX_CHILDREN; i++) {
                if (raiz->filhos[i] != NULL) return 0; 			// Verifica se esse nó tem filhos, se não tem, apagar. 
            }
            return 1; // pode apagar este nó (está vazio)
        } else {
            printf("Palavra [%s] nao encontrada nesta sequencia.\n", palavra);
            return 0;
        }
    }

    int indice = sequencia[pos] - '0';
    if (indice < 0 || indice > 9 || raiz->filhos[indice] == NULL) return 0;

    // Chamada recursiva
    if (removerPalavraInterna(raiz->filhos[indice], sequencia, pos + 1, palavra)) {
        free(raiz->filhos[indice]);
        raiz->filhos[indice] = NULL;

        // Se o nó atual não tem palavra e nenhum filho, pode ser apagado
        if (raiz->palavra == NULL) {
        	int i;
            for (i = 0; i < MAX_CHILDREN; i++) {
                if (raiz->filhos[i] != NULL) return 0;
            }
            return 1; 
        }
    }

    return 0;
}

void removerPalavra(TrieNode *raiz, const char *sequencia, const char *palavra) {
    removerPalavraInterna(raiz, sequencia, 0, palavra);
}


void imprimirTodas(TrieNode *raiz, char *sequenciaAtual, int profundidade) {
    if (raiz == NULL) return;

    // Se existe uma palavra neste nó, imprime
    if (raiz->palavra != NULL) {
        sequenciaAtual[profundidade] = '\0'; // Finaliza string
        printf("%s - %s\n", sequenciaAtual, raiz->palavra);
    }

    // Percorre todos os filhos possíveis (0 a 9)
    int i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        if (raiz->filhos[i] != NULL) {
            sequenciaAtual[profundidade] = i + '0'; // adiciona o dígito como caractere
            imprimirTodas(raiz->filhos[i], sequenciaAtual, profundidade + 1);
        }
    }
    
}


void traduzirSequencia(TrieNode *raiz, const char *sequencia) {
    TrieNode *atual = raiz;

    // 1. Percorrer a sequência para chegar ao nó principal
    int i;
    for (i = 0; sequencia[i] != '\0'; i++) {
        int indice = sequencia[i] - '0';

        if (atual->filhos[indice] == NULL) {
            printf("Nenhuma palavra encontrada para a sequencia [%s].\n", sequencia);
            return;
        }

        atual = atual->filhos[indice];
    }

    // 2. Mostrar a palavra principal e ramificações
    int encontrou = 0;
    while (atual != NULL) {
        if (atual->palavra != NULL) {
            if (encontrou == 0) {
                printf("Palavras encontradas para a sequencia [%s]:\n", sequencia);
                encontrou = 1;
            }
            printf("- %s\n", atual->palavra);
        }
        atual = atual->filhos[0];  // percorre as ramificações
    }

    if (encontrou == 0) {
        printf("Nenhuma palavra encontrada para a sequencia [%s].\n", sequencia);
    }
}


void liberarTrie(TrieNode *raiz) {
    if (raiz == NULL) return;

    // Libera todos os filhos recursivamente
    int i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        if (raiz->filhos[i] != NULL) {
            liberarTrie(raiz->filhos[i]);
        }
    }

    // Libera a palavra (se existir)
    if (raiz->palavra != NULL) {
        free(raiz->palavra);
    }

    // Libera o próprio nó
    free(raiz);
}
