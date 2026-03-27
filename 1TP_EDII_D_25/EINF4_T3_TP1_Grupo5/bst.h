#ifndef BST_H
#define BST_H

typedef struct No {
    int chave;
    struct No *esq;//ponteiro da subárvore esquerda
    struct No *dir;//ponteiro da subárvore direita
} No;

//Operações
No* inserir(No* arv, int chave);
No* remover(No* arv, int chave);
void imprimirPreOrdem(No* arv);
No* pesquisar(No* arv, int chave);
int encontrarSucessor(No* arv, int chave);
int contarPrimos(No* arv);

#endif

