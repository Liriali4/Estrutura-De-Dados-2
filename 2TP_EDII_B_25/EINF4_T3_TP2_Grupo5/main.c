#include <stdio.h>
#include <string.h>
#include <locale.h>
#include "funcoes.c"

int main() {
	
	setlocale(LC_ALL,"");
	
    Hash* tabela = criarHash(10);
    NoTST* trie = NULL;
    char palavra[TAM_MAX_PALAVRA];
    char buffer[TAM_MAX_PALAVRA];
    int opcao, valor;

    do {
        printf("\n\n================== MENU ==================\n\n");
        printf("\n------- Desafio 1 (Trie TST) -------\n\n");
        printf("[1] Inserir palavra \n");
        printf("[2] Remover palavra\n");
        printf("[3] Imprimir em ordem alfabética\n");
        printf("[4] Pesquisar palavra\n");
        printf("\n------- Desafio 2 (Hash Table) -------\n\n");
        printf("[5] Inserir valor\n");
        printf("[6] Remover valor\n");
        printf("[7] Imprimir\n");
        printf("[8] Pesquisar valor\n");
        printf("[0] Sair\n");
        printf(">> Opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                printf("Palavra a inserir: ");
                fgets(palavra, TAM_MAX_PALAVRA, stdin);
                palavra[strcspn(palavra, "\n")] = '\0';
                trie = inserirTST(trie, palavra);
                break;
            case 2:
                printf("Palavra a remover: ");
                fgets(palavra, TAM_MAX_PALAVRA, stdin);
                palavra[strcspn(palavra, "\n")] = '\0';
                trie = removerTST(trie, palavra);
                break;
            case 3:
                printf("Palavras na Trie:\n");
                imprimirTST(trie, buffer, 0);
                break;
            case 4:
                printf("Palavra a pesquisar: ");
                fgets(palavra, TAM_MAX_PALAVRA, stdin);
                palavra[strcspn(palavra, "\n")] = '\0';
                if (pesquisarTST(trie, palavra))
                    printf("Encontrada!\n");
                else
                    printf("Nao encontrada.\n");
                break;
			case 5:
                printf("Valor a inserir: ");
                scanf("%d", &valor);
                inserirHash(tabela, valor);
                break;
            case 6:
                printf("Valor a remover: ");
                scanf("%d", &valor);
                removerHash(tabela, valor);
                break;
            case 7:
                imprimirHash(tabela);
                break;
            case 8:
                printf("Valor a pesquisar: ");
                scanf("%d", &valor);
                pesquisarHash(tabela, valor);
                break;
            
            case 0:
                printf("A sair...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}

