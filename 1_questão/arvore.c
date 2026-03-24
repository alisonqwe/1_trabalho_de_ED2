#include "arvore.h"

struct assinatura {
  int cpf;
  int cod_forma;
  int data_assinatura;
  int data_vencimento;
  float valor;
  Assinatura *dir;
  Assinatura *esq;
};

struct usuario {

  char *nome;
  char *endereço;
  int data_nascimento;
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