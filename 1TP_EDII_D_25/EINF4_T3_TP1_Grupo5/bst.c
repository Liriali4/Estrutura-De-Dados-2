#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "bst.h"


No* novoNo(int chave) {
    No* novo = (No*)malloc(sizeof(No)); // Aloca memória para o novo nó
    novo->chave = chave; // Atribui a chave
    novo->esq = NULL; // Inicializa o filho esquerdo como NULL
    novo->dir = NULL; // Inicializa o filho direito como NULL
    return novo; // Retorna o novo nó
}


No* inserirNo(No* arv, int chave) {
    if (arv == NULL)
        return novoNo(chave); // Se a árvore está vazia, cria um novo nó

    if (chave > arv->chave) {
        // Se a chave é maior, insere na subárvore direita
        arv->dir = inserirNo(arv->dir, chave);
    }
    if (chave < arv->chave) {
        // Se a chave é menor, insere na subárvore esquerda
        arv->esq = inserirNo(arv->esq, chave);
    }
    return arv; // Retorna a árvore atualizada
}


void imprimirPreOrdem(No* arv) {
    if (arv != NULL) {
        printf("%d, ", arv->chave); // Imprime o valor da raiz
        imprimirPreOrdem(arv->esq); // Depois a subárvore esquerda
        imprimirPreOrdem(arv->dir); // Depois a subárvore direita
    }
}

// Função que encontra o nó com o menor valor em uma sub-árvore
No* encontrarMinimo(No* arv) {
    // Enquanto existir filho à esquerda, continua descendo
    while (arv && arv->esq != NULL)
        arv = arv->esq;
    // O nó mais à esquerda é o menor
    return arv;
}

// Função que remove um nó com uma determinada chave da árvore
No* remover(No* arv, int chave) {
	
	if (pesquisar(arv, chave)){
	    			
	    // Se a chave a remover for menor que a chave atual,
	    // continua procurando na subárvore esquerda
	    if (chave < arv->chave)
	        arv->esq = remover(arv->esq, chave);
	
	    // Se a chave a remover for maior que a chave atual,
	    // continua procurando na subárvore direita
	    else if (chave > arv->chave)
	        arv->dir = remover(arv->dir, chave);
	
	    else {
	        // Caso 1: o nó não tem filho à esquerda (ou seja, tem apenas filho direito ou nenhum)
	        if (arv->esq == NULL) {
	            No* temp = arv->dir; // Guarda o filho direito (pode ser NULL se não tiver nenhum)
	            free(arv);           // Liberta a memória do nó atual
	    		printf("Valor removido com sucesso ..\n");
	            return temp;         // Retorna o filho direito para o pai ligar
	        }
	        // Caso 2: o nó não tem filho à direita (tem apenas filho esquerdo)
	        else if (arv->dir == NULL) {
	            No* temp = arv->esq; // Guarda o filho esquerdo (pode ser NULL se não tiver nenhum)
	            free(arv);           // Liberta a memória do nó atual
	    		printf("Valor removido com sucesso ..\n");
	            return temp;         // Retorna o filho esquerdo para o pai ligar
	        }
	
	        // Caso 3: o nó tem dois filhos
	        // Precisamos encontrar o sucessor (menor valor da subárvore direita)
	        No* temp = encontrarMinimo(arv->dir);
	
	        // Copiamos o valor do sucessor para o nó atual
	        arv->chave = temp->chave;
	
	        // E agora removemos o sucessor da subárvore direita
	        arv->dir = remover(arv->dir, temp->chave);
	    }
	    
	    printf("Valor removido com sucesso ..\n");
	    // No final, retornamos a raiz atualizada
	    return arv;
    }else{
       	printf("\nNão é possível remover o valor pois ele não existe na árvore.\n");
	    return arv;       	
	}
}


No* pesquisar(No* arv, int chave) {
    if (arv == NULL || arv->chave == chave)
        return arv; // Achou o nó ou árvore vazia

    if (chave < arv->chave)
        return pesquisar(arv->esq, chave); // Procura na esquerda
    else
        return pesquisar(arv->dir, chave); // Procura na direita
}


int encontrarSucessor(No* arv, int chave) {
    No* atual = pesquisar(arv, chave);
    if (atual == NULL) return -1;

    // Caso 1: tem subárvore direita
    if (atual->dir != NULL) {
        No* min = encontrarMinimo(atual->dir);
        return min ? min->chave : -1;
    }

    // Caso 2: não tem subárvore direita
    No* sucessor = NULL;
    No* antecessor = arv;
	//Procurar pelo maior antecessor
    while (antecessor != NULL && antecessor != atual) {
        if (chave < antecessor->chave) {
            sucessor = antecessor;
            antecessor = antecessor->esq;
        } else {
            antecessor = antecessor->dir;
        }
    }

    return sucessor ? sucessor->chave : -1;
}


// Função para verificar se um número é primo
int ehPrimo(int num) {
    int i;
    if (num <= 1) return 0; // 0 e 1 não são primos
    if (num == 2) return 1; // 2 é primo
    if (num % 2 == 0) return 0; // Pares não são primos

    // Testa divisibilidade por números ímpares até a raiz quadrada
    for (i = 3; i <= sqrt(num); i += 2) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

int contarPrimos(No* arv) {
    if (arv == NULL) return 0; // Se árvore vazia, retorna 0

    int conta = 0;
    if (ehPrimo(arv->chave))
        conta = 1; // Se o valor atual é primo, soma 1

    // Soma o resultado da esquerda + direita
    return conta + contarPrimos(arv->esq) + contarPrimos(arv->dir);
}


