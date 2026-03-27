// tad.h
#ifndef TAD_H
#define TAD_H

#include <stdbool.h>

#define TAM_HASH 2
#define LIMITE 50
#define MAX_WORDS 10
#define MAX_CHILDREN 10

// --------------------------- Autenticação (HASH) ---------------------------
typedef struct {
    char email[LIMITE];
    char password[LIMITE];
    bool ocupado;
} Usuario;

typedef struct {
    Usuario tabela[TAM_HASH];
    int quantidade;
} HashUsuarios;

HashUsuarios* criarHashUsuarios();
bool registrarUsuario(HashUsuarios* h, const char* email, const char* senha);
bool login(HashUsuarios* h, const char* email, const char* senha);
void imprimirUsuarios(HashUsuarios* h);
bool validarEmail(const char* email);

// --------------------------- Comunicação (TRIE) ---------------------------
typedef struct TrieNode {
    char* palavra;
    struct TrieNode* filhos[MAX_CHILDREN];
} TrieNode;

TrieNode* criarTrie();
void inserirPalavra(TrieNode* raiz, const char* palavra, bool silencioso);
bool procurarPalavra(TrieNode *raiz, const char *palavra);
bool removerPalavra(TrieNode *raiz, const char *palavra);
void imprimirTodasPalavrasTrie(TrieNode* raiz, char* prefixo);
void imprimirPalavras(TrieNode *raiz, int nivel); // declaração correta
void traduzirSequencia(TrieNode* raiz, const char* sequencia);
void carregar_ficheiro_na_trie(TrieNode* raiz, const char* nome);
void liberarTrie(TrieNode* raiz);

#endif

