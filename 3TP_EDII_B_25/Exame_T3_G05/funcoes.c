#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "tad.h"

// =========================== AUTENTICAÇÃO (HASH) ============================

HashUsuarios* criarHashUsuarios() {
    HashUsuarios* h = (HashUsuarios*) malloc(sizeof(HashUsuarios));
    h->quantidade = 0;
    int i;
    for (i = 0; i < TAM_HASH; i++) {
        h->tabela[i].ocupado = false;
    }
    return h;
}

bool validarEmail(const char* email) {
    int arroba = 0;
    int i;
    for (i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') arroba++;
        if (strchr(" /:;<>[],", email[i])) return false;
    }
    if (arroba != 1 || email[0] == '@') return false;

    char* ponto = strchr(email, '.');
    char* at = strchr(email, '@');
    return (ponto && ponto > at);
}

bool registrarUsuario(HashUsuarios* h, const char* email, const char* senha) {
    if (!validarEmail(email)) {
        printf("E-mail inválido. Tente novamente.\n");
        return false;
    }

    if (h->quantidade >= TAM_HASH) {
        printf("Máximo de usuários atingido!\n");
        return false;
    }
	int i;
    for (i = 0; i < TAM_HASH; i++) {
        if (h->tabela[i].ocupado && strcmp(h->tabela[i].email, email) == 0) {
            printf("Erro: Email %s já existe!\n", email);
            return false;
        }
    }

    for (i = 0; i < TAM_HASH; i++) {
        if (!h->tabela[i].ocupado) {
            strcpy(h->tabela[i].email, email);
            strcpy(h->tabela[i].password, senha);
            h->tabela[i].ocupado = true;
            h->quantidade++;
            printf("Registro realizado com sucesso!\n");
            return true;
        }
    }

    return false;
}

bool login(HashUsuarios* h, const char* email, const char* senha) {
    int i;
	for (i = 0; i < TAM_HASH; i++) {
        if (h->tabela[i].ocupado && strcmp(h->tabela[i].email, email) == 0) {
            if (strcmp(h->tabela[i].password, senha) == 0) {
                printf("Login bem-sucedido para o usuário: %s\n", email);
                return true;
            } else {
                printf("Senha incorreta.\n");
                return false;
            }
        }
    }
    printf("Usuário não encontrado.\n");
    return false;
}

void imprimirUsuarios(HashUsuarios* h) {
	int i;
    for (i = 0; i < TAM_HASH; i++) {
        if (h->tabela[i].ocupado) {
            printf("- Email: %s\n", h->tabela[i].email);
        }
    }
}

// =========================== TRADUÇÃO COM TRIE ============================

char letra_para_numero(char c) {
    c = tolower(c);
    if (strchr("abc", c)) return '2';
    if (strchr("def", c)) return '3';
    if (strchr("ghi", c)) return '4';
    if (strchr("jkl", c)) return '5';
    if (strchr("mno", c)) return '6';
    if (strchr("pqrs", c)) return '7';
    if (strchr("tuv", c)) return '8';
    if (strchr("wxyz", c)) return '9';
    return ' ';
}

void traduzir_palavra_para_sequencia(const char *palavra, char *sequencia) {
    int i;
    for (i = 0; palavra[i] != '\0'; i++) {
        sequencia[i] = letra_para_numero(palavra[i]);
    }
    sequencia[i] = '\0';
}

TrieNode* criarTrie() {
    TrieNode *no = (TrieNode*) malloc(sizeof(TrieNode));
    no->palavra = NULL;
    int i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        no->filhos[i] = NULL;
    }
    return no;
}

void inserirPalavra(TrieNode *raiz, const char *palavra, bool silencioso) {
    if (procurarPalavra(raiz, palavra)) {
    	 if (!silencioso)
    	printf("A palavra '%s' já foi inserida.\n", palavra);
    	return;
	}
    
	char seq[100];
    traduzir_palavra_para_sequencia(palavra, seq);

    TrieNode *atual = raiz;
    int i = 0;

    while (seq[i] != '\0') {
        int index = seq[i] - '0';
        if (atual->filhos[index] == NULL)
            atual->filhos[index] = criarTrie();
        atual = atual->filhos[index];
        i++;
    }

    if (atual->palavra == NULL) {
        atual->palavra = strdup(palavra);
    } else {
        // Se já existe, adiciona a alternativa em um nó filho '0'
        int zero = 0;
        while (atual->filhos[zero] != NULL) {
            atual = atual->filhos[zero];
        }
        atual->filhos[zero] = criarTrie();
        atual->filhos[zero]->palavra = strdup(palavra);
    }
}

void imprimirAlternativas(TrieNode* no) {
    if (!no) return;

    if (no->palavra)
        printf("- %s\n", no->palavra);

    if (no->filhos[0])
        imprimirAlternativas(no->filhos[0]);  // continua descendo por 0
}

void traduzirSequencia(TrieNode *raiz, const char *sequencia) {
    TrieNode *base = raiz;
    TrieNode *atual = raiz;
    int i = 0;

    // Primeiro, percorre até o nó-base (sem o último 0)
    int len = strlen(sequencia);
    int limite = (sequencia[len - 1] == '0') ? len - 1 : len;

    while (i < limite) {
        int index = sequencia[i] - '0';
        if (index < 0 || index > 9 || atual->filhos[index] == NULL) {
            printf(" Sequência inválida ou não encontrada.\n");
            return;
        }
        atual = atual->filhos[index];
        i++;
    }

    base = atual;

    if (base->palavra)
        printf(" Palavra principal: %s\n", base->palavra);
    else
        printf(" Nenhuma palavra principal encontrada.\n");

    // Se termina em 0, mostrar alternativas
    if (sequencia[len - 1] == '0' && base->filhos[0]) {
        printf("\n Alternativas encontradas:\n");
        imprimirAlternativas(base->filhos[0]);
    }
}


bool procurarPalavra(TrieNode *raiz, const char *palavra) {
    if (!raiz) return false;

    if (raiz->palavra && strcmp(raiz->palavra, palavra) == 0)
        return true;
	int i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        if (procurarPalavra(raiz->filhos[i], palavra))
            return true;
    }

    return false;
}


bool removerPalavra(TrieNode *raiz, const char *palavra) {
    char seq[100];
    traduzir_palavra_para_sequencia(palavra, seq);
    TrieNode *atual = raiz;
    int i = 0;

    while (seq[i] != '\0') {
        int index = seq[i] - '0';
        if (atual->filhos[index] == NULL) return false;
        atual = atual->filhos[index];
        i++;
    }

    if (atual->palavra && strcmp(atual->palavra, palavra) == 0) {
        free(atual->palavra);
        atual->palavra = NULL;
        return true;
    }

    // Procurar e remover nas alternativas
    int j;
    for (j = 0; j < MAX_CHILDREN; j++) {
        TrieNode *alt = atual->filhos[j];
        if (alt && alt->palavra && strcmp(alt->palavra, palavra) == 0) {
            free(alt->palavra);
            alt->palavra = NULL;
            return true;
        }
    }

    return false;
}

bool trieVazia(TrieNode *raiz) {
    if (!raiz) return true;
    if (raiz->palavra) return false;
	int i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        if (raiz->filhos[i] && !trieVazia(raiz->filhos[i]))
            return false;
    }

    return true;
}

void imprimirTodasPalavrasTrie(TrieNode *raiz, char *prefixo) {
    if (!raiz) return;

    if (trieVazia(raiz)) {
        printf("\nNenhuma palavra carregada na Trie.\n");
        return;
    }

    printf("\n Palavras registadas na Trie:\n\n");
    imprimirPalavras(raiz, 0);
}

void imprimirPalavras(TrieNode *raiz, int nivel) {
    if (!raiz) return;
	int i;
    if (raiz->palavra) {
        printf(" - %s\n", raiz->palavra);
    }

    for (i = 0; i < MAX_CHILDREN; i++) {
        imprimirPalavras(raiz->filhos[i], nivel + 1);
    }
}


void liberarTrie(TrieNode *raiz) {
    if (!raiz) return;
	int i;
    for (i = 0; i < MAX_CHILDREN; i++) {
        liberarTrie(raiz->filhos[i]);
    }

    if (raiz->palavra) free(raiz->palavra);
    free(raiz);
}

void carregar_ficheiro_na_trie(TrieNode *raiz, const char *nome) {
    FILE *f = fopen(nome, "r");
    if (!f) {
        printf("Erro ao abrir o ficheiro '%s'.\n", nome);
        return;
    }

    char palavra[100];
    int total = 0;

    while (fscanf(f, "%s", palavra) != EOF) {
        inserirPalavra(raiz, palavra,true);
        total++;
    }

    fclose(f);
    printf("%d palavras carregadas do ficheiro '%s'.\n", total, nome);
}

