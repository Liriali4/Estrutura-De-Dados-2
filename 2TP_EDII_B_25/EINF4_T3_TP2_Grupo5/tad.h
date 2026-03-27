#ifndef TAD_H
#define TAD_H

#define TAM_MAX_PALAVRA 100

// ===== HASH =====
typedef struct Hash {
    int tamanho;
    int* table;
} Hash;

Hash* criarHash(int tamanho);
void inserirHash(Hash* h, int val);
void removerHash(Hash* h, int val);
void imprimirHash(Hash* h);
void pesquisarHash(Hash* h, int val);

// ===== TRIE TST =====
typedef struct NoTST {
    char caractere;
    int fimDePalavra;
    struct NoTST *esq, *meio, *dir;
} NoTST;

NoTST* criarNo(char caractere);
NoTST* inserirTST(NoTST* raiz, const char *palavra);
NoTST* removerTST(NoTST* raiz, char *palavra);
void imprimirTST(NoTST* raiz, char* buffer, int profundidade);
int pesquisarTST(NoTST* raiz, const char* palavra);

#endif

