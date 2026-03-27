#include <stdio.h>
#include <stdlib.h>


// Estrutura da tabela hash
typedef struct Hash {
    int tamanho;
    int* table;
} Hash;


Hash* criarHash(int tamanho) {
    Hash* h = (Hash*) malloc(sizeof(Hash));
    h->tamanho = tamanho;
    h->table = (int*) malloc(tamanho * sizeof(int*));
    for(int i=0;i<tamanho;i++){
    	h->table[i]=NULL;
	}
   
    return h;
}


int Funcao_hash(Hash* h, int val) {
    return val % h->tamanho;
}

int funcao_sond_lin(Hash*h,int val){
	int index=Funcao_hash(h,val);
	int  i=1;
	int novo_index=index;
	while((h->table[novo_index])!=NULL){
		novo_index=(index+i)% h->tamanho;
		i++;
		if(i > (h->tamanho)){
			return -1;
		}
		
	
	}
	return novo_index;
}
void inserir(Hash* h, int val) {
	int index = Funcao_hash(h, val);
	 if((h->table[index]!=NULL) ||(h->table[index]!=-1)){
	 
    	 int reindex=funcao_sond_lin(h,val);
    	  if(reindex==-1){
         	printf("TABELA CHEIA\n");
         	return;
		 } 
		 else{
		 
    	    h->table[reindex]=val;
          	 }
      
	}
   else if (h->table[index]==-1){
   
    
   h->table[index]=val;
}
}



void imprimir(Hash* h) {
    for (int i = 0; i < h->tamanho; i++) {
        printf("%d",i);
        printf(" --> %d", h->table[i]);
     
        printf("\n");
    }
}

void remover(Hash*h,int val){
	bool  encontrado=false;
	for(int i=0;i<h->tamanho;i++){
		if(h->table[i]==val){
			h->table[i]=-1;
		    encontrado=true;
			
		}
	
	}
	
	if(encontrado){
		printf("Valor %d eliminado da Tabela HASH",val);
	}
	else{
		printf("Valor n encontrado na Tabela HASH");
	}
}

void pesquisar(Hash*h,int val){
		bool  encontrado=false;
		int temp;
	  for(int i=0;i<h->tamanho;i++){
		if(h->table[i]==val){
		    encontrado=true;
			 
		}
	
	}
	
	if(encontrado){
		printf("Valor %d encontrado na Tabela HASH",val);
		
	}
	else{
		printf("Valor n encontrado na Tabela HASH");
	}
}

int main() {
    int a[] = {15, 11, 27, 8, 12,1,7};
    int n = sizeof(a) / sizeof(a[0]);

    Hash* h = criarHash(7);

    for (int i = 0; i < n; i++) {
        inserir(h, a[i]);
    }
     
   
     
  

    imprimir(h);
    remover(h,8);
   puts("");
    imprimir(h);
    pesquisar(h,12);
      
    return 0;
}
