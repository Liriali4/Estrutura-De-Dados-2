// trie.h
#ifndef TRIE_H
#define TRIE_H


#define MAX_CHILDREN 10   // 0 a 9

typedef struct TrieNode {
    struct TrieNode *filhos[MAX_CHILDREN]; 		// ponteiros para filhos (0-9)
    char *palavra;             					// apenas uma palavra
} TrieNode;

// Funções da Trie
TrieNode* criarNo();
void inserirPalavra(TrieNode *raiz, const char *sequencia, const char *palavra);
void procurarPalavra(TrieNode *raiz, const char *palavra);
void removerPalavra(TrieNode *raiz, const char *sequencia, const char *palavra);
void imprimirTodas(TrieNode *raiz, char *sequenciaAtual, int profundidade);
void traduzirSequencia(TrieNode *raiz, const char *sequencia);
void liberarTrie(TrieNode *raiz);

#endif
