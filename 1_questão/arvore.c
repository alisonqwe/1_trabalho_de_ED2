#include "arvore.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct data {

  int dia;
  int mes;
  int ano;
};
struct assinatura {
  char *cpf;
  int cod_forma;
  Data data_assinatura;
  Data data_vencimento;
  float valor;
  Assinatura *dir;
  Assinatura *esq;
};

struct usuario {
  char *CPF;
  char *nome;
  char *endereço;
  Data data_nascimento;
  Usuario *dir;
  Usuario *esq;
};

struct forma_assinatura {
  int cod_forma;
  int num_livros;
  int num_generos;
  char *tipo;
  float valor_mes;
  float valor_ano;
  Forma_assinatura *prox;
};

struct genero {
  int cod_genero;
  char *nome;
  Livro *end_livro;
};

struct livro {
  int ISBN;
  char *titulo;
  char *autor;
  char *editora;
  int edicao;
  int ano_publicacao;
  Livro *dir;
  Livro *esq;
};

// função para buscar um usuario em uma arvore pelo o seu cpf

int buscar_usuario(Usuario *user, char *cpf) {

  int achou = 0;

  if (user != NULL) {

    if (strcmp(user->CPF, cpf) == 0) {
      achou = 1;

    } else if (strcmp(cpf, user->CPF) < 0) {
      achou = buscar_usuario(user->esq, cpf);

    } else if (strcmp(cpf, user->CPF) > 0) {
      achou = buscar_usuario(user->dir, cpf);
    }
  }

  return achou;
}
// ISSO AQUI FAZ TUDO PARTE DA FUNÇÕA DE CADASTRA ASSINANTES 
// ----------------------------------------------------------------------------------------------
// função para validar o cpf que usuario digitar pois so vai aceitar 11 digitos
// de 0 a 9
int verificar_cpf(char *cpf) {

  int valido = 1, i = 0;

  if (strlen(cpf) != 11) {

    valido = 0;
  }

  while (cpf[i] != '\0') {
    if (!isdigit((unsigned char)cpf[i])) {

      valido = 0;
    }

    i++;
  }

  return valido;
}
// função que receber os dados que o usuario digitar e validar ja o cpf 
void ler_dados_usuario(char *cpf, char *nome, char *endereco, Data *data) {

  printf("CPF: ");
  scanf("%11[^\n]", cpf);
  getchar();

  while (!verificar_cpf(cpf)) {
    printf("CPF invalido, tente novamente: ");
    scanf("%11[^\n]", cpf);
    getchar();
  }

  printf("Nome: ");
  scanf("%99[^\n]", nome);
  getchar();

  printf("Endereco: ");
  scanf("%99[^\n]", endereco);
  getchar();

  printf("Nascimento - dia: ");
  scanf("%d", &data->dia);

  printf("Nascimento - mes: ");
  scanf("%d", &data->mes);

  printf("Nascimento - ano: ");
  scanf("%d", &data->ano);
}

// função para criar um novo objeto usuario
Usuario *criar_usuario(char *nome, char *cpf, char *endereco, Data *nasciento) {

  Usuario *user = (Usuario *)malloc(sizeof(Usuario));

  if (user != NULL) {
    user->CPF = (char *)malloc(strlen(cpf) + 1);
    user->nome = (char *)malloc(strlen(nome) + 1);
    user->endereço = (char *)malloc(strlen(endereco) + 1);

    strcpy(user->CPF, cpf);
    strcpy(user->nome, nome);
    strcpy(user->endereço, endereco);

    user->data_nascimento.dia=nasciento->dia;
    user->data_nascimento.mes=nasciento->mes;
    user->data_nascimento.ano=nasciento->ano;
    user->dir = NULL;
    user->esq = NULL;
  }

  return user;
}
// -----------------------------------------------------------------------------------------
int cadastra_assinates(Usuario **user, Usuario *usuario) {
 
  int sucesso= 0;

  if ((*user)==NULL) {

    *user=usuario;
    sucesso=1;
  
  }else if (strcmp(usuario->CPF, (*user)->CPF) < 0) {
    sucesso = cadastra_assinates(&((*user)->esq),usuario);
  
  }else if (strcmp(usuario->CPF, (*user)->CPF) > 0)
  {
     sucesso = cadastra_assinates(&((*user)->dir),usuario);
  }else {
      sucesso =0;
  }



  return sucesso;
}
