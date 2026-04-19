#include "clube_avl.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <time.h>

#define MAX 100

int main() {
  Forma_assinatura *Raiz_forma;
  Usuario *Raiz_use, *usuario;
  Livro *Raiz_liv, *livro;
  Lista_generos *Lista_estatica_generos;
  Assinatura *Raiz_ass, *assinatura;
  Raiz_use = NULL, usuario = NULL, livro = NULL, Raiz_liv = NULL,
  Lista_estatica_generos = NULL, Raiz_ass = NULL, assinatura = NULL,
  Raiz_forma = NULL;

  char nome[100], cpf[12], endereco[100], titulo[100], autor[100], editora[100];
  Data *data, *data_ass, *data_venc;
  data = NULL, data_venc = NULL, data_ass = NULL;
  data = alocar_data(data);
  data_venc = alocar_data(data_venc);
  data_ass = alocar_data(data_ass);

  float valor;
  int menu, isbn, ano, edicao, cod, cod_genero, controla_while = 1;
  // esse 5000 vai ser a quantidade de elementos que vai ter na arvore aonde var
  // ser buscado
  teste_busca_questao3b(150000);

  //   while (controla_while) {
  //     printf("========================================\n");
  //     printf(" CADASTRO\n");
  //     printf("  1  - Cadastrar Assinante\n");
  //     printf("  2  - Cadastrar Forma de Assinatura\n");
  //     printf("  3  - Cadastrar Assinatura\n");
  //     printf("  4  - Cadastrar Genero\n");
  //     printf("  5  - Cadastrar Livro\n");
  //     printf("----------------------------------------\n");
  //     printf(" CONSULTAS\n");
  //     printf("  6  - Mostrar todos os Assinantes\n");
  //     printf("  7  - Mostrar todas as Assinaturas\n");
  //     printf("  8  - Mostrar Assinaturas por Forma\n");
  //     printf("  9  - Mostrar todas as Formas\n");
  //     printf("  10 - Mostrar todos os Generos\n");
  //     printf("  11 - Mostrar Generos Assinados\n");
  //     printf("  12 - Mostrar Livros de um Genero\n");
  //     printf("  13 - Mostrar Vencimento por CPF\n");
  //     printf("----------------------------------------\n");
  //     printf(" REMOCAO\n");
  //     printf("  14 - Remover Assinatura (se vencida)\n");
  //     printf("  15 - Remover Assinante (sem assinatura ativa)\n");
  //     printf("----------------------------------------\n");
  //     printf("  0  - Sair\n");
  //     printf("========================================\n");
  //     printf("Opcao: ");
  //     scanf("%d", &menu);
  //     getchar();

  //     switch (menu) {

  //     /* i) Cadastrar Assinante */
  //     case 1:
  //       printf("\n--- CADASTRAR ASSINANTE ---\n");
  //       ler_dados_usuario(cpf, nome, endereco, &data);
  //       usuario = criar_usuario(nome, cpf, endereco, data);
  //       if (cadastrar_assinantes(&Raiz_use, usuario) == 1)
  //         printf("\nAssinante cadastrado com sucesso!\n");
  //       else
  //         printf("\nERRO: CPF ja cadastrado.\n");
  //       break;

  //     /* ii) Cadastrar Forma de Assinatura */
  //     case 2:
  //       printf("\n--- CADASTRAR FORMA DE ASSINATURA ---\n");
  //       if (verificar_quantidade_generos(Lista_estatica_generos)==0) { //
  //       guard removido
  //         printf("ERRO: Cadastre livros e generos antes de criar uma
  //         forma.\n"); break;
  //       }
  //       if (cadastrar_forma(&Raiz_forma, Lista_estatica_generos) == 1)
  //         printf("\nForma de assinatura cadastrada com sucesso!\n");
  //       else
  //         printf("\nERRO: Codigo duplicado ou dados invalidos.\n");
  //       break;

  //     /* iii) Cadastrar Assinatura */
  //     case 3:
  //       printf("\n--- CADASTRAR ASSINATURA ---\n");
  //       if (Raiz_use == NULL) {
  //         printf("ERRO: Nenhum assinante cadastrado ainda.\n");
  //         break;
  //       }
  //       if (Raiz_forma == NULL) {
  //         printf("ERRO: Nenhuma forma de assinatura cadastrada ainda.\n");
  //         break;
  //       }
  //       if (ler_dados_assinatura(cpf, &cod, &data_ass, &data_venc, &valor,
  //                                Raiz_use, Raiz_forma) == 1) {
  //         assinatura = criar_assinatura(cpf, cod, data_ass, data_venc,
  //         valor); if (cadastra_assinatura(&Raiz_ass, assinatura) == 1)
  //           printf("\nAssinatura cadastrada com sucesso!\n");
  //         else
  //           printf("\nERRO: CPF ja possui assinatura cadastrada.\n");
  //       } else {
  //         printf("\nERRO: CPF nao encontrado ou forma invalida.\n");
  //       }
  //       break;

  //     /* iv) Cadastrar Genero */
  //     case 4:
  //       printf("\n--- CADASTRAR GENERO ---\n");
  //       if (verificar_quantidade_generos(Lista_estatica_generos)==0){ //
  //       guard removido
  //         printf("ERRO: Cadastre livros primeiro (o genero e criado "
  //                "automaticamente ao cadastrar um livro).\n");
  //         break;
  //       }
  //       if (ler_dados_generos(nome, &cod_genero, Lista_estatica_generos) >=
  //       0) {
  //         if (cadastra_genero(&Lista_estatica_generos, cod_genero, nome) ==
  //         1)
  //           printf("\nGenero nomeado com sucesso!\n");
  //         else
  //           printf("\nERRO: Falha ao nomear genero.\n");
  //       } else {
  //         printf("\nERRO: Codigo nao encontrado, genero sem livros, ou nome
  //         ja "
  //                "existe.\n");
  //       }
  //       break;

  //     /* v) Cadastrar Livro */
  //     case 5:
  //       printf("\n--- CADASTRAR LIVRO ---\n");
  //       ler_dados_livro(&isbn, titulo, autor, editora, &edicao, &ano,
  //       &cod_genero,
  //                       Raiz_liv);
  //       livro = criar_livro(isbn, titulo, autor, editora, edicao, ano);
  //       if (Cadastrar_Livros(&Raiz_liv, livro) == 1) {
  //         printf("Livro inserido na arvore de livros.\n");
  //         if (cadastra_livro_genero(livro, cod_genero,
  //         &Lista_estatica_generos) ==
  //             1)
  //           printf("Livro vinculado ao genero com sucesso!\n");
  //         else
  //           printf("ERRO: Falha ao vincular livro ao genero.\n");
  //       } else {
  //         printf("\nERRO: ISBN ja cadastrado.\n");
  //       }
  //       break;

  //     /* vi) Mostrar todos os Assinantes */
  //     case 6:
  //       printf("\n--- TODOS OS ASSINANTES ---\n");
  //       if (Raiz_use == NULL)
  //         printf("Nenhum assinante cadastrado.\n");
  //       else
  //         mostrar_usuarios(Raiz_use);
  //       break;

  //     /* vii) Mostrar todas as Assinaturas */
  //     case 7:
  //       printf("\n--- TODAS AS ASSINATURAS ---\n");
  //       if (Raiz_ass == NULL)
  //         printf("Nenhuma assinatura cadastrada.\n");
  //       else
  //         mostrar_assinaturas(Raiz_ass);
  //       break;

  //     /* viii) Mostrar Assinaturas por Forma */
  //     case 8:
  //       printf("\n--- ASSINATURAS POR FORMA ---\n");
  //       if (Raiz_ass == NULL) {
  //         printf("Nenhuma assinatura cadastrada.\n");
  //         break;
  //       }
  //       printf("Codigo da forma: ");
  //       scanf("%d", &cod);
  //       getchar();
  //       mostrar_assinaturas_por_forma(Raiz_ass, cod);
  //       break;

  //     /* ix) Mostrar todas as Formas */
  //     case 9:
  //       printf("\n--- TODAS AS FORMAS DE ASSINATURA ---\n");
  //       if (Raiz_forma == NULL)
  //         printf("Nenhuma forma cadastrada.\n");
  //       else
  //         mostrar_formas(Raiz_forma);
  //       break;

  //     /* x) Mostrar todos os Generos */
  //     case 10:
  //       printf("\n--- TODOS OS GENEROS ---\n");
  //       mostrar_generos(Lista_estatica_generos);
  //       break;

  //     /* xi) Mostrar Generos Assinados */
  //     case 11:
  //       printf("\n--- GENEROS ASSINADOS ---\n");
  //       if (Raiz_ass == NULL) {
  //         printf("Nenhuma assinatura cadastrada.\n");
  //         break;
  //       }
  //       if (Raiz_forma == NULL) {
  //         printf("Nenhuma forma cadastrada.\n");
  //         break;
  //       }
  //       mostrar_generos_assinados(Raiz_ass, Raiz_forma);
  //       break;

  //     /* xii) Mostrar Livros de um Genero */
  //     case 12:
  //       printf("\n--- LIVROS DE UM GENERO ---\n");
  //       if (verificar_quantidade_generos(Lista_estatica_generos)==0) { //
  //       guard removido
  //         printf("Nenhum genero cadastrado.\n");
  //         break;
  //       }
  //       printf("Codigo do genero: ");
  //       scanf("%d", &cod_genero);
  //       getchar();
  //       mostrar_livros_por_genero(Lista_estatica_generos, cod_genero);
  //       break;

  //     /* xiii) Mostrar Vencimento por CPF */
  //     case 13:
  //       printf("\n--- VENCIMENTO DA ASSINATURA ---\n");
  //       if (Raiz_ass == NULL) {
  //         printf("Nenhuma assinatura cadastrada.\n");
  //         break;
  //       }
  //       printf("CPF: ");
  //       scanf("%11[^\n]", cpf);
  //       getchar();
  //       mostrar_vencimento(Raiz_ass, cpf);
  //       break;

  //     /* xiv) Remover Assinatura (se vencida) */
  //     case 14:
  //       printf("\n--- REMOVER ASSINATURA ---\n");
  //       if (Raiz_ass == NULL) {
  //         printf("Nenhuma assinatura cadastrada.\n");
  //         break;
  //       }
  //       printf("CPF do assinante: ");
  //       scanf("%11[^\n]", cpf);
  //       getchar();
  //       if (remover_assinatura(&Raiz_ass, cpf) == 1)
  //         printf("\nAssinatura removida com sucesso!\n");
  //       else
  //         printf(
  //             "\nERRO: Assinatura nao encontrada ou ainda nao esta
  //             vencida.\n");
  //       break;

  //     /* xv) Remover Assinante (sem assinatura ativa) */
  //     case 15:
  //       printf("\n--- REMOVER ASSINANTE ---\n");
  //       if (Raiz_use == NULL) {
  //         printf("Nenhum assinante cadastrado.\n");
  //         break;
  //       }
  //       printf("CPF do assinante: ");
  //       scanf("%11[^\n]", cpf);
  //       getchar();
  //       if (remover_assinante(&Raiz_use, Raiz_ass, cpf) == 1)
  //         printf("\nAssinante removido com sucesso!\n");
  //       else
  //         printf("\nERRO: Assinante nao encontrado ou ainda possui assinatura
  //         "
  //                "ativa.\n");
  //       break;

  //     case 0:
  //       printf("\nSaindo...\n");
  //       free(data);
  //       free(data_ass);
  //       free(data_venc);
  //       controla_while = 0;
  //       break;

  //     default:
  //       printf("\nOpcao invalida! Tente novamente.\n");
  //     }
  //   }

  free(data);
  free(data_ass);
  free(data_venc);

  return 0;
}