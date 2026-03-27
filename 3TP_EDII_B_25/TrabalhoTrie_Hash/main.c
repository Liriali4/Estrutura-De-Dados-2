#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trie.c"

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

int main(int argc, char *argv[]) {
	TrieNode *raiz = criarNo();
    int opcao;
    char palavra[100], sequencia[100];

    do {
        printf("\n==============MENU==============\n");
        printf("1. Inserir palavra\n");
        printf("2. Procurar palavra\n");
        printf("3. Remover palavra\n");
        printf("4. Imprimir todas\n");
        printf("5. Traduzir sequencia\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                printf("Palavra: ");
                scanf("%s", palavra);
                printf("Sequencia numerica: ");
                scanf("%s", sequencia);
                inserirPalavra(raiz, sequencia, palavra);
                break;
                // Para teste, as palavras e sequência veêm do ficheiro e não do usuário.
                
            case 2:
    			printf("Digite a palavra a procurar: ");
    			scanf("%s", palavra);
    			procurarPalavra(raiz, palavra);
    			break;
    			
    		case 3:
    			printf("Palavra a remover: ");
    			scanf("%s", palavra);
    			printf("Sequencia numerica da palavra: ");
    			scanf("%s", sequencia);
    			removerPalavra(raiz, sequencia, palavra);
    			break;
           
            case 4: {
                char sequenciaTemp[100];
                imprimirTodas(raiz, sequenciaTemp, 0);
                break;
            }
                
            case 5:
    			printf("Digite a sequencia numerica: ");
    			scanf("%s", sequencia);
    			traduzirSequencia(raiz, sequencia);
    			break;
    			
    			
    		case 0:
    			// Nada a fazer aqui. O loop vai sair.
    			break;    
                
                
            default:
                printf("Opcao invalida, tente novamente.\n");
        }

    } while (opcao != 0);
    
    liberarTrie(raiz); // libera toda a memória usada pela Trie

    return 0;
}
