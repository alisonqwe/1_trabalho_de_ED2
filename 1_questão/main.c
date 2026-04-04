#include "arvore.h"
#include <stdlib.h>
#include <stdio.h>







int main(){

    Usuario * Raiz_use, *usuario;
    Livro * Raiz_liv, *livro;
    Assinatura *Raiz_ass, * assinatura;
    Raiz_use=NULL, usuario =NULL,Raiz_liv=NULL,livro=NULL, Raiz_ass= NULL,assinatura=NULL;

    char nome[100], cpf[12], endereco[100],titulo[100],autor[100],editora[100];
    Data *data;
    data=NULL;
    int menu,isbn,ano,edicao ;

     while (1) {
        printf("\nMENU:\n");
        printf("1 - Cadastrar Assinantes\n");
        printf("2 -Cadastrar Livros\n");
         printf("3- Mostrar usuario cadastrado\n");
        printf("4- Sair\n");
        printf("Opcao: ");
        scanf("%d", &menu);

        switch (menu) {

        case 1:
           
            ler_dados_usuario(cpf, nome, endereco, data);
            usuario= criar_usuario(nome, cpf, endereco, data);
            cadastra_assinates(&Raiz_use, usuario);
            // printf("\nUsuario criado com sucesso!\n");
            break;
            
        case 2:
            ler_dados_livro(&isbn, titulo,autor, editora, &edicao, &ano);
            livro=criar_livro(isbn, titulo, autor, editora, edicao, ano);
            Cadastrar_Livros(&Raiz_liv, livro);
            
            break;

        case 4:
            printf("Saindo...\n");
            free(Raiz_use);
             free(Raiz_liv);
            break;

        default:
            printf("Opcao invalida!\n");
        }
    }





return 0;

}