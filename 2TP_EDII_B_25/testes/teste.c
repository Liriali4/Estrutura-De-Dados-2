#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_MAX_PALAVRA 100

// Definição da estrutura do nó da Trie TST
typedef struct NoTST {
    char caractere;
    int fimDePalavra;
    struct NoTST *esq, *meio, *dir;
} NoTST;

// Função para criar um novo nó
NoTST* criarNo(char caractere) {
    NoTST* no = (NoTST*)malloc(sizeof(NoTST));
    no->caractere = caractere;
    no->fimDePalavra = 0;
    no->esq = no->meio = no->dir = NULL;
    return no;
}

// Função para inserir palavra na TST
NoTST* inserir(NoTST* raiz, const char *palavra) {
    if (!palavra || *palavra == '\0') return raiz;

    if (!raiz)
        raiz = criarNo(*palavra);

    if (*palavra < raiz->caractere)
        raiz->esq = inserir(raiz->esq, palavra);
    else if (*palavra > raiz->caractere)
        raiz->dir = inserir(raiz->dir, palavra);
    else {
        if (*(palavra + 1))
            raiz->meio = inserir(raiz->meio, palavra + 1);
        else
            raiz->fimDePalavra = 1;
    }
    return raiz;
}

// Imprimir palavras em ordem alfabética
void imprimirEmOrdem(NoTST* raiz, char* buffer, int profundidade) {
    if (!raiz) return;

    imprimirEmOrdem(raiz->esq, buffer, profundidade);

    buffer[profundidade] = raiz->caractere;
    if (raiz->fimDePalavra) {
        buffer[profundidade + 1] = '\0';
        printf(" - %s\n", buffer);
    }

    imprimirEmOrdem(raiz->meio, buffer, profundidade + 1);

    imprimirEmOrdem(raiz->dir, buffer, profundidade);
}

// Função pesquisar palavra na TST
int pesquisar(NoTST* raiz, const char* palavra) { 
    if (!raiz || !palavra || *palavra == '\0') return 0;  

    if (*palavra < raiz->caractere)
        return pesquisar(raiz->esq, palavra);
    else if (*palavra > raiz->caractere)
        return pesquisar(raiz->dir, palavra);
    else {
        if (*(palavra + 1) == '\0')
            return raiz->fimDePalavra;
        return pesquisar(raiz->meio, palavra + 1);
    }
}

// Função de remoção da palavra na TST
NoTST* removerPalavra(NoTST *raiz, char *palavra) {
    if (raiz == NULL || palavra == NULL || *palavra == '\0') return raiz;

    char c = *palavra;

    if (c < raiz->caractere) {
        raiz->esq = removerPalavra(raiz->esq, palavra);
    } else if (c > raiz->caractere) {
        raiz->dir = removerPalavra(raiz->dir, palavra);
    } else {
        if (*(palavra + 1) != '\0') {
            raiz->meio = removerPalavra(raiz->meio, palavra + 1);
        } else {
            // Chegou ao último caractere da palavra
            raiz->fimDePalavra = 0;
        }
    }

    // Verifica se este nó pode ser liberado
    if (raiz->fimDePalavra == 0 && raiz->esq == NULL && raiz->meio == NULL && raiz->dir == NULL) {
        free(raiz);
        return NULL;
    }

    return raiz;
}

// Menu principal
int main() {
    NoTST* raiz = NULL;
    char palavra[TAM_MAX_PALAVRA];
    char buffer[TAM_MAX_PALAVRA];
    int opcao;

    do {
        printf("\n=====================================\n");
        printf("          MENU PRINCIPAL\n");
        printf("=====================================\n");
        printf("[1] Inserir palavra\n");
        printf("[2] Remover palavra\n");
        printf("[3] Imprimir em ordem alfabetica\n");
        printf("[4] Pesquisar palavra\n");
        printf("[0] Sair\n");
        printf("-------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // Limpar buffer

        switch(opcao) {
            case 1:
                printf("\n> Digite a palavra a inserir: ");
                fgets(palavra, TAM_MAX_PALAVRA, stdin);
                palavra[strcspn(palavra, "\n")] = '\0';
                raiz = inserir(raiz, palavra);
                printf(">> Palavra [%s] inserida com sucesso!\n", palavra);
                break;
            case 2:
                printf("\n> Digite a palavra a remover: ");
    			fgets(palavra, TAM_MAX_PALAVRA, stdin);
    			palavra[strcspn(palavra, "\n")] = '\0';

    			if (pesquisar(raiz, palavra)) {
        			raiz = removerPalavra(raiz, palavra);
        			printf(">> Palavra [%s] removida.\n", palavra);
    			} else {
        			printf(">> Palavra [%s] NAO ENCONTRADA na Trie. Nenhuma remocao realizada.\n", palavra);
    			}
    			break;
            case 3:
                printf("\n--- Palavras na Trie em ordem alfabetica ---\n");
                imprimirEmOrdem(raiz, buffer, 0);
                break;
            case 4:
                printf("Digite a palavra a pesquisar: ");
                fgets(palavra, TAM_MAX_PALAVRA, stdin);
                palavra[strcspn(palavra, "\n")] = '\0';
                if (pesquisar(raiz, palavra))
                    printf("Palavra encontrada!\n");
                else
                    printf("Palavra nao encontrada!\n");
                break;
            case 0:
                printf("\nEncerrando o programa... Ate logo!\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}
