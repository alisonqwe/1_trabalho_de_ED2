#include "arvore.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
  Forma_assinatura *Raiz_forma;
  Usuario *Raiz_use, *usuario;
  Livro *Raiz_liv, *livro;
  Lista_generos *Lista_estatica_generos;
  Genero *genero;
  Assinatura *Raiz_ass, *assinatura;
  Raiz_use = NULL, usuario = NULL, livro = NULL, Raiz_liv = NULL, genero = NULL,
  Lista_estatica_generos = NULL, Raiz_ass = NULL, assinatura = NULL,
  Raiz_forma = NULL;

  char nome[100], cpf[12], endereco[100], titulo[100], autor[100], editora[100];
  Data *data, *data_ass,*data_venc;
  data=NULL,data_venc=NULL,data_ass=NULL;
  data=alocar_data(data);
  data_venc=alocar_data(data_venc);
  data_ass=alocar_data(data_ass);

  float valor;
  int menu, isbn, ano, edicao, cod, cod_genero,controla_while=1;

 Lista_estatica_generos =iniciar_lista(Lista_estatica_generos);

  while (controla_while) {
    printf("\nMENU:\n");
    printf("1 - Cadastrar Assinantes\n");
    printf("2 - Cadastrar Assinaturas:\n");
    printf("3 -Cadastrar Livros\n");
    printf("4 -Cadastra genero\n");
    printf("5- Mostrar usuario cadastrado\n");
    printf("6- Sair\n");
    printf("Opcao: ");
    scanf("%d", &menu);

    switch (menu) {

    case 1:

      ler_dados_usuario(cpf, nome, endereco, &data);
      usuario = criar_usuario(nome, cpf, endereco, data);
      if (cadastrar_assinantes(&Raiz_use, usuario) == 1) {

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
      ler_dados_livro(&isbn, titulo, autor, editora, &edicao, &ano, &cod_genero,
                      Raiz_liv);
      livro = criar_livro(isbn, titulo, autor, editora, edicao, ano);

      if (Cadastrar_Livros(&Raiz_liv, livro) == 1) {

        printf("Livro cirado e adicionado a arvore de livros\n");

        if (cadastra_livro_genero(livro, cod_genero, &Lista_estatica_generos) ==
            1) {

          printf("\nLivro cadastrado no genero ccom sucesso!\n");

        } else {
          printf("\nERRO!\n");
        }

      } else {
        printf("\nERRO!\n");
      }

      break;

    case 4:

      if (ler_dados_generos(nome, &cod_genero, Lista_estatica_generos) >= 0) {

        if (cadastra_genero(&Lista_estatica_generos, cod_genero, nome) == 1) {
          printf("\nGenero cadastrado com sucesso!\n");

        } else {
          printf("\nERRO!\n");
        }
      }
      break;

    case 6:
      printf("Saindo...\n");
      free(Raiz_use);
      controla_while =0;
      break;

    default:
      printf("Opcao invalida!\n");
    }
  }

  return 0;
}