#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define max_users 2
#define limit 50

typedef struct regist{
	char email[limit];
	char  password[limit];
	struct regist*prox;
}user;

typedef struct list{
	user*head;
	int size;
}l_users;

l_users*criarlist(){
	l_users*newlist=(l_users*)calloc(1,sizeof(l_users));
	newlist->head=NULL;
 newlist->size=0;
	return newlist;
}
user*criar_user(char*email,char*password){
	user*newuser =(user*)malloc(sizeof(user));
	strcpy(newuser->email,email);
	

	strcpy(newuser->password,password);
	
	newuser->prox=NULL;
	
	return newuser;
}
bool validacao_email(char* email)
{
	int contador = 0;
	int i;

    for (i = 0; i < strlen(email); i++)
    {
        if (email[i] == '@')
        {
            contador++;
        }

        if (email[i] == ' ' || email[i] == '/' || email[i] == ':'
            || email[i] == ';' || email[i] == '<' || email[i] == '>'
            || email[i] == ',' || email[i] == '[' || email[i] == ']')
        {
            return false;
        }
    }

    if (contador == 1)
    {
        if (email[0] != '@')
        {
            char* ponto = strchr(email, '.');

            if (ponto != NULL && ponto> strchr(email, '@'))
            {
                return true;
            }
        }
    }

    return false;
}

void*registrar(l_users*l,char*email,char*password){
	user*q=criar_user(email,password);
    
    bool   Valid_email=false;
     Valid_email=validacao_email(email);
     
   
     
      if(Valid_email==false){
      	printf("E-mail invalido...Tente Novamente\n");
	  }

else{
	 for(int i=0;i<l->size;i++) {
	    if(strcmp(q[i].email,email)==0){
	     	printf("Erro, email %s ja existe...Tente outro!!\n",email);
	     	return NULL;
	  	   } 
	  }

	if((l->size)>=max_users){
		printf("\nLista Cheia...");
	}
else{

	if(l->head==NULL){
		l->head=q;
			l->size++;
			
	}
	else{
	    q->prox=l->head;
		l->head=q;
		l->size++;
	  
	}
	printf("\nRegistro bem sucedido!!!\n");
	}

}
}
void imprimir_l(l_users*l){
	if(l->head==NULL){
		printf("Lista Vazia");
		
	}

else{
	user*q=l->head;
	while(q!=NULL){
		printf("Email:%s\n",q->email);
		printf("Pass:%s\n",q->password);
	
		q=q->prox;
		
		}

	}
}
bool login(l_users*l,char*email,char*password){
	 user*q=l->head;
	for(int i=0;i<l->size;i++){
	   if(strcmp(q[i].email,email)==0){
	       if(strcmp(q[i].password,password)==0){
	     	  printf("Login bem sucedido pra usuario %s \n",email);
	     	  return true;
	  	    } 
	  	    else{
	  	    	printf("Senha Incorrecta!! \n");
	  	    	return false;
			  }
	  	   } 
	}
	printf("Email %s n enconrado\n",email);
	return false;
}

int main (){
	int opt;
		char email[limit];
 		char password [limit];
 		l_users*h=criarlist();
	do{
		printf("\nOPCOES:\n");
     	printf("1-Cadastro\n");
		printf("2-Iniciar Sessao\n");
		printf("3-Imprimir Lista de Usuarios Registrados\n");
		printf("0-Sair\n");
		printf("R- ");
		scanf("%d",&opt);
	   while(getchar()!='\n');
 	switch(opt){
 		case 1:
 			printf("\n----Cadastro-----\n");
 			printf("Email:\n");
 			scanf("%s",&email);
 			printf("Password:\n");
 			scanf("%s",&password);
 			 registrar(h,email,password);
 			break;
 		case 2:
 			printf("\n----INICIAR SESSAO-----\n");
 			printf("Email:\n");
 			scanf("%s",&email);
 			printf("Password:\n");
 			scanf("%s",&password);
 			 login(h,email,password);
 			break;
 		case 3:
 			 imprimir_l(h);
 			 break;
 		case 0:
 			 printf("A terminar o  programa...\n");
 			 break;
 		default:
 			 printf("Esta opcao n existe\n");
			
		}
		
	}while(opt!=0);
	
 return 0;
}
