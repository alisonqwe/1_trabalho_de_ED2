#include "arvore.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  Forma_assinatura *Raiz_forma;
  Usuario *Raiz_use, *usuario;
  Livro *Raiz_liv, *livro;
  Assinatura *Raiz_ass, *assinatura;
  Raiz_use = NULL, usuario = NULL, Raiz_liv = NULL, livro = NULL,
  Raiz_ass = NULL, assinatura = NULL, Raiz_forma = NULL;

  char nome[100], cpf[12], endereco[100], titulo[100], autor[100], editora[100];
  Data *data, *data_ass, *data_venc;
  data = NULL, data_venc = NULL, data_ass = NULL;

  float valor;
  int menu, isbn, ano, edicao, cod;

  while (1) {
    printf("\nMENU:\n");
    printf("1 - Cadastrar Assinantes\n");
    printf("2 - Cadastrar Assinaturas:\n");
    printf("3 -Cadastrar Livros\n");
    printf("4- Mostrar usuario cadastrado\n");
    printf("5- Sair\n");
    printf("Opcao: ");
    scanf("%d", &menu);

    switch (menu) {

    case 1:

      ler_dados_usuario(cpf, nome, endereco, &data);
      usuario = criar_usuario(nome, cpf, endereco, data);
      if (cadastra_assinates(&Raiz_use, usuario) == 1) {

        printf("\nAssinante cadastrado com sucesso!\n");

      } else {
        printf("\nERRO!\n");
      }

      break;

    case 2:
      if (ler_dados_assinatura(cpf, &cod, &data_ass, &data_venc, &valor,
                               Raiz_use, Raiz_forma) == 1) {

        assinatura = criar_assinatura(cpf, cod, data_ass, data_venc, valor);

        if (cadastra_assinatura(&Raiz_ass, assinatura) == 1) {

          printf("\nAssinatura cadastrada com sucesso!\n");

        } else {
          printf("\nERRO!\n");
        }
      }

      break;
    case 3:
      ler_dados_livro(&isbn, titulo, autor, editora, &edicao, &ano);
      livro = criar_livro(isbn, titulo, autor, editora, edicao, ano);
      Cadastrar_Livros(&Raiz_liv, livro);

      break;

    case 5:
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