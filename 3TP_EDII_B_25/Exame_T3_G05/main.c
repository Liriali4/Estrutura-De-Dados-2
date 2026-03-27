#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "funcoes.c"

#ifdef _WIN32
    #include <windows.h>
    #define CLEAR "cls"
#else
    #include <unistd.h>
    #define CLEAR "clear"
#endif

// ----------- Cores (somente no Windows) -------------
void setColor(int cor) {
    #ifdef _WIN32
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), cor);
    #endif
}

void pausar() {
    int c;
    printf("\nPressione ENTER para continuar...");
    while ((c = getchar()) != '\n' && c != EOF); // limpa buffer
    getchar(); // espera ENTER de verdade
}

void printErro(const char *msg) {
    setColor(12); // vermelho
    printf("\n[ERRO]: %s\n", msg);
    setColor(15);
}

void printSucesso(const char *msg) {
    setColor(10); // verde
    printf("\n[SUCESSO]: %s\n", msg);
    setColor(15);
}

// ----------- Cabeçalho visual bonito -------------
void desenharCabecalho() {
    setColor(11);
    printf("+------------------------------------------+\n");
    printf("¦   SISTEMA DE COMUNICAÇÃO CODIFICADA     ¦\n");
    printf("+------------------------------------------+\n");
    setColor(15);
}

// ----------- Menu da TRADUÇÃO (TRIE) -------------
void menu_traducao(TrieNode *raiz) {
    int op;
    char palavra[100], sequencia[100];

    do {
        system(CLEAR);
        desenharCabecalho();
        setColor(14); printf("        MENU DE TRADUÇÃO\n"); setColor(15);
        printf("1 - Inserir nova palavra\n");
        printf("2 - Procurar palavra\n");
        printf("3 - Remover palavra\n");
        printf("4 - Imprimir todas as palavras\n");
        printf("5 - Traduzir sequência numérica\n");
        printf("6 - Carregar o ficheiro 'palavras.txt'\n");
        printf("0 - Voltar ao menu inicial\n");
        printf("Escolha: ");
        scanf("%d", &op); 
		printf("\n");
		getchar();

        switch (op) {
            case 1:
                printf("Digite a nova palavra: ");
                scanf("%s", palavra);
                inserirPalavra(raiz, palavra, false);
                printSucesso("Palavra inserida com sucesso.");
                pausar();
                break;

            case 2:
                printf("Digite a palavra a procurar: ");
                scanf("%s", palavra);
                if (procurarPalavra(raiz, palavra)){
				    printSucesso("Palavra encontrada.");
                    pausar();
                    }
                else{
                    printErro("Palavra não encontrada.");
                    pausar();
                    }
                break;

            case 3:
                printf("Digite a palavra a remover: ");
                scanf("%s", palavra);
                if (removerPalavra(raiz, palavra)){
                    printSucesso("Palavra removida com sucesso.");
                    pausar();
                }else{
                    printErro("Palavra não encontrada para remoção.");
                    pausar();
                }
                break;

            case 4:
                imprimirTodasPalavrasTrie(raiz, "");
                pausar();
                break;

            case 5:
                printf("Digite a sequência numérica: ");
                scanf("%s", sequencia);
                traduzirSequencia(raiz, sequencia);
                pausar();
                break;
			
			case 6:
                carregar_ficheiro_na_trie(raiz, "palavras.txt");
                pausar();
			break;
			
            case 0:
                printf("Voltando ao menu inicial...\n");
                break;

            default:
                printErro("Opção inválida!");
        }

    } while (op != 0);
}


// ----------- MENU INICIAL (Autenticação) -------------
int main() {
    setlocale(LC_ALL, "");

    int opt;
    char email[LIMITE], password[LIMITE];
    HashUsuarios *usuarios = criarHashUsuarios();

    do {
        system(CLEAR);
        desenharCabecalho();
        setColor(14); printf("           MENU INICIAL\n"); setColor(15);
        printf("+------------------------------+\n");
        printf("¦ 1 - Cadastrar novo usuário   ¦\n");
        printf("¦ 2 - Iniciar sessão           ¦\n");
        printf("¦ 3 - Ver usuários registados  ¦\n");
        printf("¦ 0 - Sair                     ¦\n");
        printf("+------------------------------+\n");
        printf("Escolha: ");
        scanf("%d", &opt); while (getchar() != '\n');

        switch (opt) {
            case 1:
                system(CLEAR);
                desenharCabecalho();
                printf("Email: ");
                scanf("%s", email);
                printf("Password: ");
                scanf("%s", password);
				if (!registrarUsuario(usuarios, email, password)) {
    				printErro("Falha ao cadastrar.");
				}else{
				printSucesso("Usuário registrado com sucesso.");
				}
				getchar();

                break;

            case 2: {
                system(CLEAR);
                desenharCabecalho();
                printf("Email: ");
                scanf("%s", email);
                printf("Password: ");
                scanf("%s", password);

                if (login(usuarios, email, password)) {                	
					printSucesso("Login efectuado com sucesso.");
                    char resposta;
                    printf("\nDeseja carregar o ficheiro 'palavras.txt'? (s/n): ");
                    scanf(" %c", &resposta); getchar();
					TrieNode *raiz = criarTrie();
                    if (resposta == 's' || resposta == 'S') {
                        carregar_ficheiro_na_trie(raiz, "palavras.txt");

                        menu_traducao(raiz);
                        liberarTrie(raiz);
                    } else {
                        menu_traducao(raiz);
                    }
                }else {	
					printErro("Falha ao fazer login.");
    				getchar();
				}
                break;
            }

            case 3:
                system(CLEAR);
                desenharCabecalho();
                printf("Usuários registados:\n");
                imprimirUsuarios(usuarios);
                break;

            case 0:
                printf("Encerrando o programa...\n");
                break;

            default:
                printErro("Opção inválida!");
        }

        printf("\nPressione ENTER para continuar...");
        getchar();

    } while (opt != 0);

    return 0;
}

