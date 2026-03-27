#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define max_users 2
#define limit 50

typedef struct regist {
    char email[limit];
    char password[limit];
    struct regist* prox;
} user;

user* HASH_TABLE[max_users] = {NULL};

int hash(char* email) {
    int soma = 0;
    for (int i = 0; email[i] != '\0'; i++) {
        soma += email[i];
    }
    return soma % max_users;
}

user* criar_user(char* email, char* password) {
    user* newuser = (user*)malloc(sizeof(user));
    strcpy(newuser->email, email);
    strcpy(newuser->password, password);
    newuser->prox = NULL;
    return newuser;
}

bool validacao_email(char* email) {
    int contador = 0;
    for (int i = 0; i < strlen(email); i++) {
        if (email[i] == '@') contador++;
        if (strchr(" /:;<>[],", email[i])) return false;
    }
    if (contador == 1 && email[0] != '@') {
        char* ponto = strchr(email, '.');
        if (ponto && ponto > strchr(email, '@')) {
            return true;
        }
    }
    return false;
}

void registrar(char* email, char* password) {
    if (!validacao_email(email)) {
        printf("E-mail invalido... Tente novamente\n");
        return;
    }

    int id = hash(email);
    user* q = criar_user(email, password);
    q->prox = HASH_TABLE[id];
    HASH_TABLE[id] = q;
    printf("Cadastro feito com sucesso!\n");
}

bool login(char* email, char* password) {
    int id = hash(email);
    user* q = HASH_TABLE[id];

    while (q != NULL) {
        if (strcmp(q->email, email) == 0) {
            if (strcmp(q->password, password) == 0) {
                printf("Login bem-sucedido para usuario %s\n", email);
                return true;
            } else {
                printf("Senha incorreta!\n");
                return false;
            }
        }
        q = q->prox;
    }

    printf("Email %s nao encontrado\n", email);
    return false;
}

void imprimir_users() {
    for (int i = 0; i < max_users; i++) {
        user* q = HASH_TABLE[i];
        while (q != NULL) {
            printf("Email: %s\n", q->email);
            printf("Senha: %s\n", q->password);
            q = q->prox;
        }
    }
}

int main() {
    int opt;
    char email[limit];
    char password[limit];

    do {
        printf("\nOPCES:\n");
        printf("1 - Cadastro\n");
        printf("2 - Iniciar Sessao\n");
        printf("3 - Imprimir Usuarios Registrados\n");
        printf("0 - Sair\n");
        printf("R: ");
        scanf("%d", &opt);
        while (getchar() != '\n');

        switch (opt) {
            case 1:
                printf("\n----Cadastro----\n");
                printf("Email: ");
                scanf("%s", email);
                printf("Password: ");
                scanf("%s", password);
                registrar(email, password);
                break;

            case 2:
                printf("\n----Iniciar Sessao----\n");
                printf("Email: ");
                scanf("%s", email);
                printf("Password: ");
                scanf("%s", password);
                login(email, password);
                break;

            case 3:
                imprimir_users();
                break;

            case 0:
                printf("Encerrando o programa...\n");
                break;

            default:
                printf("Opção inválida!\n");
                break;
        }

    } while (opt != 0);

    return 0;
}
