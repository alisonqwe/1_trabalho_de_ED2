#include "arvore.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>







int main(){

    Usuario * Raiz, *usuario;
    Raiz=NULL, usuario =NULL;

    char nome[100], cpf[12], endereco[100];
    Data *data;
    data=NULL;
    int menu ;

     while (1) {
        printf("\nMENU:\n");
        printf("1 - Cadastrar Assinantes\n");
        printf("2 - Mostrar usuario cadastrado\n");
        printf("3 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &menu);

        switch (menu) {

        case 1:
           
            ler_dados_usuario(cpf, nome, endereco, data);
            usuario= criar_usuario(nome, cpf, endereco, data);
            cadastra_assinates(&Raiz, usuario);
            // printf("\nUsuario criado com sucesso!\n");
            break;
            
        case 2:
            
            break;

        case 3:
            printf("Saindo...\n");
            free(Raiz);
            break;

        default:
            printf("Opcao invalida!\n");
        }
    }





return 0;

}