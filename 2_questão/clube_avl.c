#include "clube_avl.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
struct data {

  int dia;
  int mes;
  int ano;
};
struct assinatura {
  int altura;
  char *CPF;
  int cod_forma;
  Data data_assinatura;
  Data data_vencimento;
  float valor;
  Assinatura *dir;
  Assinatura *esq;
};

struct usuario {

  int altura;
  char *CPF;
  char *nome;
  char *endereco;
  Data data_nascimento;
  Usuario *dir;
  Usuario *esq;
};

struct forma_assinatura {
  int cod_forma;
  int num_livros;
  int num_generos;
  Lista_generos *lista_generos_assinados;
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
  int altura;
  int ISBN;
  char *titulo;
  char *autor;
  char *editora;
  int edicao;
  int ano_publicacao;
  Livro *dir;
  Livro *esq;
};

struct lista_generos {

  Genero generos[MAX];

  int quant;
};


// -----------------------------------------------------------------------------------------
// i) Cadastrar Assinantes:

// Função para buscar um usuário em uma árvore binária de busca (BST)
// utilizando o CPF como chave.
// Serve para evitar cadastro duplicado.
Usuario *buscar_usuario(Usuario *user, char *cpf) {

  Usuario *achou;
  achou = NULL; // Inicializa como não encontrado

  // Verifica se o nó atual não é nulo
  if (user != NULL) {

    // Caso encontre o CPF exatamente igual
    if (strcmp(user->CPF, cpf) == 0) {
      achou = user;

      // Se o CPF procurado for menor, busca na subárvore esquerda
    } else if (strcmp(cpf, user->CPF) < 0) {
      achou = buscar_usuario(user->esq, cpf);

      // Se o CPF procurado for maior, busca na subárvore direita
    } else if (strcmp(cpf, user->CPF) > 0) {
      achou = buscar_usuario(user->dir, cpf);
    }
  }

  // Retorna o usuário encontrado ou NULL caso não exista
  return achou;
}

// -----------------------------------------------------------------------------------------

// Função para validar o CPF digitado pelo usuário
// Regras:
// - Deve ter exatamente 11 caracteres
// - Todos devem ser dígitos (0 a 9)
int verificar_cpf(char *cpf) {

  int valido = 1, i = 0;

  // Verifica se o tamanho é diferente de 11
  if (strlen(cpf) != 11) {
    valido = 0;
  }

  // Percorre cada caractere do CPF
  while (cpf[i] != '\0') {

    // Se algum caractere não for número, CPF inválido
    if (!isdigit((unsigned char)cpf[i])) {
      valido = 0;
    }

    i++;
  }

  // Retorna 1 (válido) ou 0 (inválido)
  return valido;
}

// -----------------------------------------------------------------------------------------

// Função para ler os dados do usuário via teclado
// Já realiza validação do CPF antes de continuar
void ler_dados_usuario(char *cpf, char *nome, char *endereco, Data **data) {

  // Leitura do CPF
  printf("CPF: ");
  scanf("%11[^\n]", cpf);
  getchar(); // limpa o buffer

  // Enquanto CPF for inválido, continua pedindo
  while (!verificar_cpf(cpf)) {
    printf("CPF invalido, tente novamente: ");
    scanf("%11[^\n]", cpf);
    getchar();
  }

  // Leitura do nome
  printf("Nome: ");
  scanf("%99[^\n]", nome);
  getchar();

  // Leitura do endereço
  printf("Endereco: ");
  scanf("%99[^\n]", endereco);
  getchar();

  // Leitura da data de nascimento
  printf("Nascimento - dia: ");
  scanf("%d", &(*data)->dia);

  printf("Nascimento - mes: ");
  scanf("%d", &(*data)->mes);

  printf("Nascimento - ano: ");
  scanf("%d", &(*data)->ano);
}

// -----------------------------------------------------------------------------------------

// Função para criar um novo usuário (alocação dinâmica)
// Copia os dados recebidos para a struct Usuario
Usuario *criar_usuario(char *nome, char *cpf, char *endereco, Data *nasciento) {

  // Aloca memória para o usuário
  Usuario *user = (Usuario *)malloc(sizeof(Usuario));

  if (user != NULL) {

    // Aloca memória para as strings (CPF, nome, endereço)
    user->CPF = (char *)malloc(strlen(cpf) + 1);
    user->nome = (char *)malloc(strlen(nome) + 1);
    user->endereco = (char *)malloc(strlen(endereco) + 1);

    // Copia os dados para dentro da struct
    strcpy(user->CPF, cpf);
    strcpy(user->nome, nome);
    strcpy(user->endereco, endereco);

    // Copia a data de nascimento
    user->data_nascimento.dia = nasciento->dia;
    user->data_nascimento.mes = nasciento->mes;
    user->data_nascimento.ano = nasciento->ano;

    // Inicializa os ponteiros da árvore
    user->dir = NULL;
    user->esq = NULL;
    // inicialização da altura
    user->altura = 0;
  }

  // Retorna o usuário criado
  return user;
}

// -----------------------------------------------------------------------------------------

// Função para inserir um usuário na árvore binária de busca (BST)
// A árvore é organizada pelo CPF (ordem usando strcmp)
int cadastrar_assinantes(Usuario **raiz, Usuario *novo) {
  int sucesso = 0;

  // Caso base: árvore vazia → insere na raiz
  if (*raiz == NULL) {
    *raiz = novo;
    sucesso = 1; // inserção realizada com sucesso

    // Se o CPF do novo for menor → vai para esquerda
  } else if (strcmp(novo->CPF, (*raiz)->CPF) < 0) {
    sucesso = cadastrar_assinantes(&((*raiz)->esq), novo);

    // Se for maior → vai para direit
  } else if (strcmp(novo->CPF, (*raiz)->CPF) > 0) {
    sucesso = cadastrar_assinantes(&((*raiz)->dir), novo);

    // Se for igual → já existe (não permite duplicidade)
  } else {
    sucesso = 0;
  }

  if (sucesso) {
    // se deu tudo certo inserir na arvore, nescecita atualizar a altura dos no,
    // e fazer o balanceamento

    (*raiz)->altura = 1 + maior(atualizar_altura_usuario((*raiz)->esq),
                                atualizar_altura_usuario((*raiz)->dir));

    balancear_usuario(raiz);
  }
  return sucesso;
}

// funções que vai fazer o balanceamento da arvore avl

int fator_balanceamento_usuario(Usuario *raiz) {

  int fb =
      atualizar_altura_usuario(raiz->esq) - atualizar_altura_usuario(raiz->dir);

  return fb;
}
// função principal do balanceamento onde vai verificar o fator balanceamento do
// no, e se tiver desbalanceado verifica tambem o fb do no filho para saber de
// vai ser uma rotação simples ou uma dupla
void balancear_usuario(Usuario **raiz) {
  int fb;
  if (*raiz != NULL) {

    fb = fator_balanceamento_usuario((*raiz));

    if (fb == 2) {
      // se esta debalanceado, verificar verifica para qual lado o filho vai
      // estar pedente
      int fb_esq = fator_balanceamento_usuario((*raiz)->esq);
      // se o filho estiver para o lado contrario, ou seja o seu fb negativo,
      // faz primero uma rotação nele
      if (fb_esq < 0) {

        rotacao_esq_usuario(&((*raiz)->esq));
      }
      rotacao_dir_usuario(raiz);

    } else if (fb == -2) {
      // se esta debalanceado, verificar verifica para qual lado o filho vai
      // estar pedente
      int fb_dir = fator_balanceamento_usuario((*raiz)->dir);
      // se o filho estiver para o lado contrario, ou seja o seu fb positivo,
      // faz primero uma rotação nele
      if (fb_dir > 0) {
        rotacao_dir_usuario(&((*raiz)->dir));
      }
      rotacao_esq_usuario(raiz);
    }
  }
}
// função que vai retornar o maior elemento
int maior(int a, int b) {

  int maior;
  if (a > b) {
    maior = a;

  } else {
    maior = b;
  }

  return maior;
}
// função que vai retornar a altura do no atual
int atualizar_altura_usuario(Usuario *raiz) {
  int alt;

  if (raiz == NULL) {
    alt = -1;

  } else {
    alt = raiz->altura;
  }

  return alt;
}
// função que vai fazer a rotação do no para a esquerda
void rotacao_dir_usuario(Usuario **raiz) {

  Usuario *auxiliar = (*raiz)->esq;
  (*raiz)->esq = auxiliar->dir;
  auxiliar->dir = (*raiz);
  // atualiza a altura do no que fez a rotação ja que ele mudou de lugar
  (*raiz)->altura = 1 + maior(atualizar_altura_usuario((*raiz)->esq),
                              atualizar_altura_usuario((*raiz)->dir));
  // atuliza a altura do no que trocou de lugar com a tambem
  auxiliar->altura = 1 + maior(atualizar_altura_usuario(auxiliar->esq),
                               atualizar_altura_usuario(auxiliar->dir));

  (*raiz) = auxiliar;
}
// função que vai fazer a rotação do no para a direita
void rotacao_esq_usuario(Usuario **raiz) {

  Usuario *auxiliar = (*raiz)->dir;
  (*raiz)->dir = auxiliar->esq;
  auxiliar->esq = (*raiz);
  // atualiza a altura do no que fez a rotação ja que ele mudou de lugar
  (*raiz)->altura = 1 + maior(atualizar_altura_usuario((*raiz)->esq),
                              atualizar_altura_usuario((*raiz)->dir));
  // atuliza a altura do no que trocou de lugar com a tambem
  auxiliar->altura = 1 + maior(atualizar_altura_usuario(auxiliar->esq),
                               atualizar_altura_usuario(auxiliar->dir));

  (*raiz) = auxiliar;
}
// -----------------------------------------------------------------------------------------
// -----------------------------------------------------------------------------------------

// -----------------------------------------------------------------------------------------
// ii) Cadastrar Forma de Assinaturas

// Função responsável por ler os dados da forma de assinatura
int ler_dados_forma(int *cod, int *num_livros, Lista_generos **lista_generos,
                    Lista_generos *r, char *tipo, float *valor_mes,
                    float *valor_ano, Forma_assinatura *raiz) {

  int cod_genero, sucesso = 1;

  // Leitura do código da forma
  printf("Codigo da forma: ");
  scanf("%d", cod);

  // Verifica se já existe uma forma com esse código (não permite duplicidade)
  if (buscar_forma(raiz, *cod) == NULL) {

    // Leitura da quantidade de livros mensais
    printf("Quantidade de livros mensais: ");
    scanf("%d", num_livros);

    // Inicializa a lista de gêneros escolhidos
    *lista_generos = iniciar_lista((*lista_generos));

    // Leitura da quantidade de gêneros
    printf("Quantidade de generos: ");
    scanf("%d", &(*lista_generos)->quant);

    // Verifica se a quantidade escolhida é menor que a quantidade disponível
    if ((*lista_generos)->quant < r->quant) {

      // Loop para selecionar os gêneros
      for (int i = 0; i < (*lista_generos)->quant; i++) {

        printf("Digite codigo do genero %d: ", i + 1);
        scanf("%d", &cod_genero);

        // Valida se o gênero existe
        while (buscar_genero(r, cod_genero) == -1) {
          printf("Codigo do genero nao encontrado, tente novamente %d: ",
                 i + 1);
          scanf("%d", &cod_genero);
        }

        // Armazena o gênero escolhido na lista
        (*lista_generos)->generos[i] = r->generos[buscar_genero(r, cod_genero)];
      }

      // Leitura do tipo de encadernação
      printf("Tipo de encadernacao: ");
      scanf(" %99[^\n]", tipo);
      getchar();

      // Leitura dos valores
      printf("Valor mensal: ");
      scanf("%f", valor_mes);

      printf("Valor anual: ");
      scanf("%f", valor_ano);

    } else {
      // Quantidade inválida de gêneros
      sucesso = 0;
    }

  } else {
    // Código já existe
    sucesso = 0;
  }

  return sucesso;
}

// -----------------------------------------------------------------------------------------

// Função que verifica se já existe uma forma com o código informado
Forma_assinatura *buscar_forma(Forma_assinatura *lista, int cod) {

  Forma_assinatura *forma = NULL;

  // Continua enquanto não chegou no fim E não encontrou
  while (lista != NULL && forma == NULL) {

    if (lista->cod_forma == cod) {
      forma = lista; // encontrou → condição do while vai parar
    } else {
      lista = lista->prox; // só avança se não encontrou
    }
  }

  return forma;
}

// -----------------------------------------------------------------------------------------

// Cria um novo nó de forma de assinatura (alocação dinâmica)
Forma_assinatura *criar_forma(int cod, int num_livros,
                              Lista_generos *lista_generos, char *tipo,
                              float valor_mes, float valor_ano) {

  Forma_assinatura *novo = (Forma_assinatura *)malloc(sizeof(Forma_assinatura));

  // Verifica falha de alocação
  if (novo != NULL) {

    // Atribui os valores básicos
    novo->cod_forma = cod;
    novo->num_livros = num_livros;
    novo->lista_generos_assinados = lista_generos;
    novo->num_generos = lista_generos->quant;

    // Aloca memória para o tipo (string)
    novo->tipo = (char *)malloc(strlen(tipo) + 1);

    // Copia o conteúdo da string
    novo->tipo = strcpy(novo->tipo, tipo);

    // Valores financeiros
    novo->valor_mes = valor_mes;
    novo->valor_ano = valor_ano;

    // Inicializa o ponteiro da lista
    novo->prox = NULL;
  }

  return novo;
}

// -----------------------------------------------------------------------------------------

// Função principal para cadastrar forma de assinatura
int cadastrar_forma(Forma_assinatura **lista, Lista_generos *raiz) {

  int cod, num_livros, sucesso = 1;
  float valor_mes, valor_ano;

  Lista_generos *lista_generos;
  lista_generos = NULL;

  char tipo[100];

  // ✔ Verifica se há gêneros cadastrados (regra do enunciado)
  if (raiz != NULL && raiz->quant > 0) {

    // Chama função para ler dados e validar
    if (ler_dados_forma(&cod, &num_livros, &lista_generos, raiz, tipo,
                        &valor_mes, &valor_ano, (*lista)) != 0) {

      Forma_assinatura *novo;
      novo = NULL;

      // Cria nova forma de assinatura
      novo = criar_forma(cod, num_livros, lista_generos, tipo, valor_mes,
                         valor_ano);

      if (novo == NULL) {
        sucesso = 0;
      } else {
        // ✔ Insere no início da lista encadeada
        novo->prox = *lista;
        *lista = novo;
      }

    } else {
      // Falha na leitura/validação
      sucesso = 0;
    }

  } else {
    // Não há gêneros cadastrados (regra do trabalho)
    sucesso = 0;
  }

  return sucesso;
}

// -----------------------------------------------------------------------------------------
// -----------------------------------------------------------------------------------------
// iii) Cadastrar Assinaturas:

// Função para validar uma data (dia, mês, ano)
int validar_data(int dia, int mes, int ano) {
  int sucesso = 1;

  // Verificações básicas
  if (ano < 0 || mes < 1 || mes > 12 || dia < 1) {
    sucesso = 0;
  }

  int dias_mes;

  // Tratamento de fevereiro (ano bissexto)
  if (mes == 2) {
    if ((ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0)) {
      dias_mes = 29;
    } else {
      dias_mes = 28;
    }
  }
  // Meses com 30 dias
  else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
    dias_mes = 30;
  }
  // Meses com 31 dias
  else {
    dias_mes = 31;
  }

  // Verifica se o dia é válido para o mês
  if (dia > dias_mes) {
    sucesso = 0;
  }

  return sucesso;
}

// -----------------------------------------------------------------------------------------

// Função responsável por ler e validar os dados da assinatura
int ler_dados_assinatura(char *cpf, int *cod, Data **data_assinatura,
                         Data **data_vencimento, float *valor, Usuario *user,
                         Forma_assinatura *forma_ass) {

  int sucesso = 1;

  // Leitura do CPF
  printf("CPF: ");
  scanf("%11[^\n]", cpf);
  getchar();

  // Validação do CPF
  while (!verificar_cpf(cpf)) {
    printf("CPF invalido, tente novamente: ");
    scanf("%11[^\n]", cpf);
    getchar();
  }

  // Verifica se o usuário existe
  if (buscar_usuario(user, cpf) == NULL) {
    printf("CPF do usuario informado não existe em assinantes!!!!\n");
    sucesso = 0;

  } else {

    // Leitura do código da forma
    printf("Codigo da forma: ");
    scanf("%d", cod);

    // Verifica se a forma existe
    if (buscar_forma(forma_ass, *cod) == NULL) {
      printf("Forma de assinatura não existe!!!!\n");
      sucesso = 0;

    } else {

      // ================= DATA DE ASSINATURA =================
      printf("Digite a data de assinatura:\n");

      do {
        printf("assinatura - dia: ");
        scanf("%d", &(*data_assinatura)->dia);

        printf("assinatura - mes: ");
        scanf("%d", &(*data_assinatura)->mes);

        printf("assinatura - ano: ");
        scanf("%d", &(*data_assinatura)->ano);

        if (!validar_data((*data_assinatura)->dia, (*data_assinatura)->mes,
                          (*data_assinatura)->ano)) {
          printf("Data invalida! Digite novamente.\n");
        }

      } while (!validar_data((*data_assinatura)->dia, (*data_assinatura)->mes,
                             (*data_assinatura)->ano));

      // ================= DATA DE VENCIMENTO =================
      printf("Digite a data de vencimento:\n");

      do {
        printf("vencimento - dia: ");
        scanf("%d", &(*data_vencimento)->dia);

        printf("vencimento - mes: ");
        scanf("%d", &(*data_vencimento)->mes);

        printf("vencimento - ano: ");
        scanf("%d", &(*data_vencimento)->ano);

        if (!validar_data((*data_vencimento)->dia, (*data_vencimento)->mes,
                          (*data_vencimento)->ano)) {
          printf("Data invalida! Digite novamente.\n");
        }

      } while (!validar_data((*data_vencimento)->dia, (*data_vencimento)->mes,
                             (*data_vencimento)->ano));

      // Leitura do valor
      printf("Digite o valor : ");
      scanf("%f", valor);
    }
  }

  return sucesso;
}

// -----------------------------------------------------------------------------------------

// Função para criar uma nova assinatura (alocação dinâmica)
Assinatura *criar_assinatura(char *cpf, int cod, Data *assinatura,
                             Data *vencimento, float valor) {

  Assinatura *nova = (Assinatura *)malloc(sizeof(Assinatura));

  // Verifica falha de alocação
  if (nova == NULL) {
    printf("Erro de alocacao!\n");
    return NULL;
  }

  // Inicializa ponteiros da árvore
  nova->dir = NULL;
  nova->esq = NULL;

  // Aloca e copia o CPF
  nova->CPF = (char *)malloc(strlen(cpf) + 1);
  strcpy(nova->CPF, cpf);

  // Atribui dados
  nova->cod_forma = cod;

  nova->data_assinatura.dia = assinatura->dia;
  nova->data_assinatura.mes = assinatura->mes;
  nova->data_assinatura.ano = assinatura->ano;

  nova->data_vencimento.dia = vencimento->dia;
  nova->data_vencimento.mes = vencimento->mes;
  nova->data_vencimento.ano = vencimento->ano;

  nova->valor = valor;

  return nova;
}

// -----------------------------------------------------------------------------------------

// Função para buscar assinatura na árvore (BST por CPF)
Assinatura *buscar_assinaturas(Assinatura *raiz, char *cpf) {

  Assinatura *achou = NULL;

  if (raiz != NULL) {

    // Encontrou
    if (strcmp(raiz->CPF, cpf) == 0) {
      achou = raiz;

      // Vai para esquerda
    } else if (strcmp(cpf, raiz->CPF) < 0) {
      achou = buscar_assinaturas(raiz->esq, cpf);

      // Vai para direita
    } else if (strcmp(cpf, raiz->CPF) > 0) {
      achou = buscar_assinaturas(raiz->dir, cpf);
    }
  }

  return achou;
}

// -----------------------------------------------------------------------------------------

// Função para inserir assinatura na árvore (BST)
int cadastra_assinatura(Assinatura **Raiz, Assinatura *nova) {

  int sucesso = 0;

  // Verifica duplicidade (CPF já existente)
  if (buscar_assinaturas(*Raiz, nova->CPF) == NULL) {

    // Árvore vazia → insere na raiz
    if ((*Raiz) == NULL) {
      *Raiz = nova;
      sucesso = 1;

      // Vai para esquerda
    } else if (strcmp(nova->CPF, (*Raiz)->CPF) < 0) {
      sucesso = cadastra_assinatura(&(*Raiz)->esq, nova);

      // Vai para direita
    } else if (strcmp(nova->CPF, (*Raiz)->CPF) > 0) {
      sucesso = cadastra_assinatura(&(*Raiz)->dir, nova);

    } else {
      sucesso = 0;
    }
  }

  if (sucesso) {
    // se deu tudo certo inserir na arvore, nescecita atualizar a altura dos no,
    // e fazer o balanceamento
    (*Raiz)->altura = 1 + maior(atualizar_altura_assinatura((*Raiz)->esq),
                                atualizar_altura_assinatura((*Raiz)->dir));

    balancear_assinatura(Raiz);
  }

  return sucesso;
}

// funções que vai fazer o balanceamento da arvore avl

// função que vai devolver o fb do no atual
int fator_balanceamento_assinatura(Assinatura *raiz) {

  int fb = atualizar_altura_assinatura(raiz->esq) -
           atualizar_altura_assinatura(raiz->dir);

  return fb;
}
// função principal que vai balancear a arvore se preciso
void balancear_assinatura(Assinatura **raiz) {
  int fb;
  if (*raiz != NULL) {
    // recebe o fb do no para depois verificar se é preciso balancear
    fb = fator_balanceamento_assinatura((*raiz));

    if (fb == 2) {
      // recebe o fb do no filho tambem pois precisa verifica para qual lado ele
      // esta pedente
      int fb_esq = fator_balanceamento_assinatura((*raiz)->esq);
      // se tiver pedente para o lado contrado, ou seja o fb de um positivo e do
      // outro negativo vai necessitar de uma rotação dupla
      if (fb_esq < 0) {

        rotacao_esq_assinatura(&((*raiz)->esq));
      }
      rotacao_dir_assinatura(raiz);

    } else if (fb == -2) {
      // recebe o fb do no filho tambem pois precisa verifica para qual lado ele
      // esta pedente
      int fb_dir = fator_balanceamento_assinatura((*raiz)->dir);
      // se tiver pedente para o lado contrado, ou seja o fb de um positivo e do
      // outro negativo vai necessitar de uma rotação dupla
      if (fb_dir > 0) {
        rotacao_dir_assinatura(&((*raiz)->dir));
      }
      rotacao_esq_assinatura(raiz);
    }
  }
}
// função que vai devolver a altura do no atual
int atualizar_altura_assinatura(Assinatura *raiz) {
  int alt;

  if (raiz == NULL) {
    alt = -1;

  } else {
    alt = raiz->altura;
  }

  return alt;
}
// função que vai fazer a rotação do no para a direita
void rotacao_dir_assinatura(Assinatura **raiz) {

  Assinatura *auxiliar = (*raiz)->esq;
  (*raiz)->esq = auxiliar->dir;
  auxiliar->dir = (*raiz);
  // atualiza a altura do no que fez a rotação ja que ele mudou de lugar
  (*raiz)->altura = 1 + maior(atualizar_altura_assinatura((*raiz)->esq),
                              atualizar_altura_assinatura((*raiz)->dir));
  // atuliza a altura do no que trocou de lugar com a tambem
  auxiliar->altura = 1 + maior(atualizar_altura_assinatura(auxiliar->esq),
                               atualizar_altura_assinatura(auxiliar->dir));

  (*raiz) = auxiliar;
}
// função que vai fazer a rotação do no para a esquerda
void rotacao_esq_assinatura(Assinatura **raiz) {

  Assinatura *auxiliar = (*raiz)->dir;
  (*raiz)->dir = auxiliar->esq;
  auxiliar->esq = (*raiz);
  // atualiza a altura do no que fez a rotação ja que ele mudou de lugar
  (*raiz)->altura = 1 + maior(atualizar_altura_assinatura((*raiz)->esq),
                              atualizar_altura_assinatura((*raiz)->dir));
  // atuliza a altura do no que trocou de lugar com a tambem
  auxiliar->altura = 1 + maior(atualizar_altura_assinatura(auxiliar->esq),
                               atualizar_altura_assinatura(auxiliar->dir));

  (*raiz) = auxiliar;
}
// -----------------------------------------------------------------------------------------

// -----------------------------------------------------------------------------------------
// ------------------------------------------------------------
// iv) Cadastrar Gêneros:

// Função para iniciar (alocar) a lista de gêneros
Lista_generos *iniciar_lista(Lista_generos *L) {

  // Aloca memória para a lista
  L = (Lista_generos *)malloc(sizeof(Lista_generos));

  // Inicializa a quantidade de gêneros como 0
  L->quant = 0;

  // Retorna a lista criada
  return L;
}
// função que vai devolver a quantidade de generos existente
// ----------------------------------------------------------------------
int verificar_quantidade_generos(Lista_generos *raiz) {

  int quant = raiz->quant;

  return quant;
}

// ----------------------------------------------------------------------

// ----------------------------------------------------------------------
// Função que busca um gênero pelo código
// Retorna a posição no vetor se encontrar
// Caso contrário, retorna -1
int buscar_genero(Lista_generos *L, int cod) {

  int achou = -1; // valor padrão (não encontrado)
  int i = 0;      // índice para percorrer o vetor
  int parar = 0;  // controle para parar o loop quando encontrar

  // Percorre o vetor até o fim ou até encontrar
  while (i < L->quant && parar == 0) {

    // Se encontrou o código
    if (L->generos[i].cod_genero == cod) {
      achou = i; // guarda a posição
      parar = 1; // encerra o loop
    }

    i++;
  }

  // Retorna posição ou -1
  return achou;
}

// ----------------------------------------------------------------------
// Função que verifica se já existe um gênero com o mesmo nome
// Retorna 1 se existir, 0 caso contrário
int verificar_nome_genero(Lista_generos *L, char *nome) {

  int i = 0;
  int achou = 0; // 0 = não encontrou

  // Percorre todos os gêneros cadastrados
  while (i < L->quant && achou == 0) {

    // Verifica se o nome não é NULL e se é igual ao informado
    if (L->generos[i].nome != NULL && strcmp(L->generos[i].nome, nome) == 0) {

      achou = 1; // nome já existe
    } else {
      i++;
    }
  }

  return achou;
}

// ----------------------------------------------------------------------
// Função que lê os dados de um gênero
// Só permite cadastrar se:
// - o código existir
// - já houver livros associados
// - ainda não tiver nome definido
// - nome não pode ser repetido
int ler_dados_generos(char *nome, int *cod, Lista_generos *L) {

  int sucesso = -1; // valor padrão (erro)
  int i;

  // Lê o código do gênero
  printf("Código do gênero: ");
  scanf("%d", cod);

  // Busca o gênero na lista
  i = buscar_genero(L, *cod);

  // Verifica condições para permitir cadastro do nome
  if (i >= 0 && L->generos[i].end_livro != NULL && // já possui livros
      L->generos[i].nome == NULL) {                // ainda não tem nome

    printf("Digite o nome do genero \n");
    scanf(" %99[^\n]", nome);

    // Garante que o nome não seja repetido
    while (verificar_nome_genero(L, nome)) {
      printf("o nome do genero digitado ja existe, tente novamente\n");
      scanf(" %99[^\n]", nome);
    }

    sucesso = i; // retorna posição válida
  }

  return sucesso;
}

// ----------------------------------------------------------------------
// Função que cria um gênero (estrutura)
// Inicializa com nome NULL (ainda não definido)
Genero criar_genero(int cod, Livro *L) {

  Genero G;

  G.nome = NULL;      // nome ainda não cadastrado
  G.cod_genero = cod; // código do gênero
  G.end_livro = L;    // ponteiro para lista/árvore de livros

  return G;
}

// ----------------------------------------------------------------------
// Função que ordena os gêneros pelo código (Bubble Sort)
void organizar_lista_generos(Lista_generos **L) {

  // Percorre o vetor
  for (int i = 0; i < (*L)->quant - 1; i++) {

    for (int k = 0; k < (*L)->quant - i - 1; k++) {

      // Se o código atual for maior que o próximo → troca
      if ((*L)->generos[k].cod_genero > (*L)->generos[k + 1].cod_genero) {

        // Troca os elementos
        Genero aux = (*L)->generos[k];
        (*L)->generos[k] = (*L)->generos[k + 1];
        (*L)->generos[k + 1] = aux;
      }
    }
  }
}

// ----------------------------------------------------------------------
// Função principal para cadastrar o nome de um gênero
int cadastra_genero(Lista_generos **L, int cod, char *nome) {

  int sucesso = -1;
  int i;

  // Busca o gênero pelo código
  i = buscar_genero((*L), cod);

  // Se encontrou o gênero
  if (i >= 0) {

    // Aloca memória para o nome
    (*L)->generos[i].nome = (char *)malloc(strlen(nome) + 1);

    // Copia o nome para o vetor
    strcpy((*L)->generos[i].nome, nome);

    sucesso = 1; // sucesso
  }

  return sucesso;
}

// ------------------------------------------------------------

// -----------------------------------------------------------------------------------------
// v) Cadastrar Livros:

// Função que lê os dados do livro digitados pelo usuário
void ler_dados_livro(int *isbn, char *titulo, char *autor, char *editoria,
                     int *edicao, int *ano, int *cod_genero, Livro *L) {

  // Leitura do ISBN
  printf("ISBN: ");
  scanf("%d", isbn);
  getchar();

  // Verifica se o ISBN já existe na árvore
  while (buscar_livros(L, *isbn) == 1) {
    printf("ISBN digitado ja existe, tente novamnete \n ");
    scanf("%d", isbn);
    getchar();
  }

  // Leitura do título
  printf("Titulo: ");
  scanf("%99[^\n]", titulo);
  getchar();

  // Leitura do autor
  printf("Autor: ");
  scanf("%99[^\n]", autor);
  getchar();

  // Leitura da editora
  printf("Editoria: ");
  scanf("%99[^\n]", editoria);
  getchar();

  // Leitura da edição
  printf("Edicao: ");
  scanf("%d", edicao);
  getchar();

  // Leitura do ano de publicação
  printf("Ano: ");
  scanf("%d", ano);
  getchar();

  // Leitura do código do gênero
  printf("codigo do gereno desse livro: ");
  scanf("%d", cod_genero);
  getchar();
}

// ----------------------------------------------------------------------
// Função que busca um livro na árvore binária (BST) pelo ISBN
// Retorna 1 se encontrar, 0 caso contrário
int buscar_livros(Livro *r, int isbn) {

  int achou = 0;

  // Verifica se a árvore não está vazia
  if (r != NULL) {

    // Encontrou o ISBN
    if (r->ISBN == isbn) {
      achou = 1;

      // Busca na subárvore esquerda
    } else if (isbn < r->ISBN) {
      achou = buscar_livros(r->esq, isbn);

      // Busca na subárvore direita
    } else if (isbn > r->ISBN) {
      achou = buscar_livros(r->dir, isbn);

    } else {
      achou = 0;
    }
  }

  return achou;
}

// ----------------------------------------------------------------------
// Função que cria (aloca) um novo livro
Livro *criar_livro(int isbn, char *titulo, char *autor, char *editora,
                   int edicao, int ano) {

  // Aloca memória para o livro
  Livro *novo = (Livro *)malloc(sizeof(Livro));

  // Aloca memória para os campos string
  novo->titulo = (char *)malloc(strlen(titulo) + 1);
  novo->autor = (char *)malloc(strlen(autor) + 1);
  novo->editora = (char *)malloc(strlen(editora) + 1);

  // Copia os dados para a estrutura
  strcpy(novo->titulo, titulo);
  strcpy(novo->autor, autor);
  strcpy(novo->editora, editora);

  // Atribui os demais dados
  novo->ISBN = isbn;
  novo->edicao = edicao;
  novo->ano_publicacao = ano;

  // Inicializa ponteiros da árvore
  novo->dir = NULL;
  novo->esq = NULL;

  return novo;
}

// ----------------------------------------------------------------------
// Função que insere o livro na árvore binária (BST por ISBN)
int Cadastrar_Livros(Livro **raiz, Livro *novo) {

  int sucesso = 0;

  // Verifica se o ISBN já não existe
  if (buscar_livros(*raiz, novo->ISBN) != 1) {

    // Se a árvore está vazia, insere na raiz
    if ((*raiz) == NULL) {

      if (novo != NULL) {
        *raiz = novo;
        sucesso = 1;
      }

      // Inserção na esquerda
    } else if (novo->ISBN < (*raiz)->ISBN) {
      sucesso = Cadastrar_Livros(&((*raiz)->esq), novo);

      // Inserção na direita
    } else if (novo->ISBN > (*raiz)->ISBN) {
      sucesso = Cadastrar_Livros(&((*raiz)->dir), novo);

    } else {
      sucesso = 0;
    }

    if (sucesso) {
      // se deu tudo certo inserir na arvore, nescecita atualizar a altura dos
      // no, e fazer o balanceamento
      (*raiz)->altura = 1 + maior(atualizar_altura_livro((*raiz)->esq),
                                  atualizar_altura_livro((*raiz)->dir));

      balancear_livro(raiz);
    }
  }

  return sucesso;
}

// funções que vai fazer o balanceamento da arvore avl

// função que vai retornar o fb do no atual
int fator_balanceamento_livro(Livro *raiz) {

  int fb =
      atualizar_altura_livro(raiz->esq) - atualizar_altura_livro(raiz->dir);

  return fb;
}
// função principal que vai balancear a arvore se preciso
void balancear_livro(Livro **raiz) {
  int fb;
  if (*raiz != NULL) {
    // recebe o fb do  no para verifica se esta pendente e para qual lado
    fb = fator_balanceamento_livro((*raiz));

    if (fb == 2) {
      // recebe o fb do no filho para verificar para qual lado ele esta pendente
      int fb_esq = fator_balanceamento_livro((*raiz)->esq);
      // se tiver pedente para o lado contrado, ou seja o fb de um positivo e do
      // outro negativo vai necessitar de uma rotação dupla
      if (fb_esq < 0) {

        rotacao_esq_livro(&((*raiz)->esq));
      }
      rotacao_dir_livro(raiz);

    } else if (fb == -2) {
      // recebe o fb do no filho para verificar para qual lado ele esta pendente
      int fb_dir = fator_balanceamento_livro((*raiz)->dir);
      // se tiver pedente para o lado contrado, ou seja o fb de um positivo e do
      // outro negativo vai necessitar de uma rotação dupla
      if (fb_dir > 0) {
        rotacao_dir_livro(&((*raiz)->dir));
      }
      rotacao_esq_livro(raiz);
    }
  }
}

// função que vai devolver a altura do no atual
int atualizar_altura_livro(Livro *raiz) {
  int alt;

  if (raiz == NULL) {
    alt = -1;

  } else {
    alt = raiz->altura;
  }

  return alt;
}
// função que vai rotacionar para a direita e atualizar a altura dos nos
void rotacao_dir_livro(Livro **raiz) {

  Livro *auxiliar = (*raiz)->esq;
  (*raiz)->esq = auxiliar->dir;
  auxiliar->dir = (*raiz);
  // atualiza a altura do no raiz que trocou de lugar
  (*raiz)->altura = 1 + maior(atualizar_altura_livro((*raiz)->esq),
                              atualizar_altura_livro((*raiz)->dir));
  // e atualiza a altura do no auxiliar que trocou de lugar com a raiz
  auxiliar->altura = 1 + maior(atualizar_altura_livro(auxiliar->esq),
                               atualizar_altura_livro(auxiliar->dir));

  (*raiz) = auxiliar;
}
// função que vai rotacionar para a esquerda e atualizar a altura dos nos
void rotacao_esq_livro(Livro **raiz) {

  Livro *auxiliar = (*raiz)->dir;
  (*raiz)->dir = auxiliar->esq;
  auxiliar->esq = (*raiz);

  // atualiza a altura do no raiz que trocou de lugar
  (*raiz)->altura = 1 + maior(atualizar_altura_livro((*raiz)->esq),
                              atualizar_altura_livro((*raiz)->dir));
  // e atualiza a altura do no auxiliar que trocou de lugar com a raiz
  auxiliar->altura = 1 + maior(atualizar_altura_livro(auxiliar->esq),
                               atualizar_altura_livro(auxiliar->dir));

  (*raiz) = auxiliar;
}
// -----------------------------------------------------------------------------------------

// ----------------------------------------------------------------------
// Função que cadastra o livro dentro de um gênero
int cadastra_livro_genero(Livro *novo, int cod_genero, Lista_generos **L) {

  int i = 0;
  int sucesso = 0;

  // Busca o gênero pelo código
  i = buscar_genero(*L, cod_genero);

  // Se o gênero já existe
  if (i >= 0) {

    // Insere o livro na árvore daquele gênero
    sucesso = Cadastrar_Livros(&((*L)->generos[i].end_livro), novo);

  } else {

    // Se o gênero não existe, cria um novo (se houver espaço)
    if ((*L)->quant < MAX) {

      // Cria novo gênero já com o livro
      (*L)->generos[(*L)->quant] = criar_genero(cod_genero, novo);

      // Incrementa quantidade
      (*L)->quant++;

      // Organiza a lista de gêneros por código
      organizar_lista_generos(L);

      sucesso = 1;
    }
  }

  return sucesso;
}

// -----------------------------------------------------------------------------------------

// Função responsável por mostrar todos os usuários cadastrados
// Percorre a árvore em ordem (esquerda, raiz, direita)
// garantindo que os CPFs sejam exibidos em ordem crescente
void mostrar_usuarios(Usuario *user) {

  // Verifica se o nó atual não é nulo
  if (user != NULL) {

    // Chamada recursiva para a subárvore da esquerda
    // (onde estão os CPFs menores)
    mostrar_usuarios(user->esq);

    // Exibe os dados do usuário atual
    printf("\n----------------------------\n");
    printf("CPF: %s\n", user->CPF);
    printf("Nome: %s\n", user->nome);
    printf("Endereco: %s\n", user->endereco);
    printf("Nascimento: %02d/%02d/%d\n", user->data_nascimento.dia,
           user->data_nascimento.mes, user->data_nascimento.ano);

    // Chamada recursiva para a subárvore da direita
    // (onde estão os CPFs maiores)
    mostrar_usuarios(user->dir);
  }
}

// Função responsável por mostrar todas as assinaturas cadastradas
// Percorre a árvore binária de assinaturas em ordem (inorder),
// garantindo exibição ordenada pelo CPF do assinante
void mostrar_assinaturas(Assinatura *r) {

  // Verifica se o nó atual não é nulo
  if (r != NULL) {

    // Percorre a subárvore da esquerda (CPFs menores)
    mostrar_assinaturas(r->esq);

    // Exibe os dados da assinatura atual
    printf("\n----------------------------\n");
    printf("CPF do assinante: %s\n", r->CPF);
    printf("Codigo da forma: %d\n", r->cod_forma);
    printf("Data da assinatura: %02d/%02d/%d\n", r->data_assinatura.dia,
           r->data_assinatura.mes, r->data_assinatura.ano);

    printf("Data de vencimento: %02d/%02d/%d\n", r->data_vencimento.dia,
           r->data_vencimento.mes, r->data_vencimento.ano);

    printf("Valor: %.2f\n", r->valor);

    // Percorre a subárvore da direita (CPFs maiores)
    mostrar_assinaturas(r->dir);
  }
}

// Função que mostra todas as assinaturas de uma determinada forma
// Percorre a árvore em ordem e filtra pelo código da forma
void mostrar_assinaturas_por_forma(Assinatura *r, int cod_forma) {

  // Verifica se o nó atual existe
  if (r != NULL) {

    // Percorre a subárvore da esquerda
    mostrar_assinaturas_por_forma(r->esq, cod_forma);

    // Verifica se a assinatura atual pertence à forma desejada
    if (r->cod_forma == cod_forma) {

      // Exibe os dados da assinatura
      printf("\n----------------------------\n");
      printf("CPF do assinante: %s\n", r->CPF);
      printf("Codigo da forma: %d\n", r->cod_forma);

      printf("Data da assinatura: %02d/%02d/%d\n", r->data_assinatura.dia,
             r->data_assinatura.mes, r->data_assinatura.ano);

      printf("Data de vencimento: %02d/%02d/%d\n", r->data_vencimento.dia,
             r->data_vencimento.mes, r->data_vencimento.ano);

      printf("Valor: %.2f\n", r->valor);
    }

    // Percorre a subárvore da direita
    mostrar_assinaturas_por_forma(r->dir, cod_forma);
  }
}

// Função responsável por mostrar todas as formas de assinatura cadastradas
// Percorre a lista encadeada de formas e exibe os dados de cada nó
void mostrar_formas(Forma_assinatura *lista) {

  // Ponteiro auxiliar para percorrer a lista
  Forma_assinatura *aux = lista;

  // Percorre a lista até o final (NULL)
  while (aux != NULL) {

    // Exibe os dados da forma de assinatura atual
    printf("\n----------------------------\n");
    printf("Codigo da forma: %d\n", aux->cod_forma);
    printf("Quantidade de livros mensais: %d\n", aux->num_livros);
    printf("Quantidade de generos mensais: %d\n", aux->num_generos);
    printf("Tipo de encadernacao: %s\n", aux->tipo);
    printf("Valor mensal: %.2f\n", aux->valor_mes);
    printf("Valor anual: %.2f\n", aux->valor_ano);

    // Avança para o próximo nó da lista
    aux = aux->prox;
  }
}
// ----------------------------------------------------------------------

// Função auxiliar (recursiva)
// Responsável por percorrer a árvore e exibir os livros
// Usa ponteiro para manter um contador único entre todas as chamadas
void mostrar_livros(Livro *l) {

  // Verifica se o nó atual existe
  if (l != NULL) {
    mostrar_livros(l->esq);

    // Exibe os dados do livro atual
    printf("\nDados do livro \n");

    printf("ISBN : %d\n", l->ISBN);                     // Código do livro
    printf("Titulo : %s\n", l->titulo);                 // Título
    printf("Autor : %s\n", l->autor);                   // Autor
    printf("Editora : %s\n", l->editora);               // Editora
    printf("Edição : %d\n", l->edicao);                 // Edição
    printf("Ano Publicação : %d\n", l->ano_publicacao); // Ano

    mostrar_livros(l->dir);
  }
}

// ----------------------------------------------------------------------

// Função responsável por mostrar todos os gêneros cadastrados
// Percorre a lista estática (vetor) de gêneros utilizando um índice
void mostrar_generos(Lista_generos *l) {

  // Verifica se existe algum gênero cadastrado
  if (l->quant != 0) {

    // Percorre o vetor de gêneros
    for (int i = 0; i < l->quant; i++) {

      // Exibe os dados do gênero atual
      printf("\n----------------------------\n");
      printf("Codigo do genero: %d\n", l->generos[i].cod_genero);
      printf("Nome do genero: %s\n", l->generos[i].nome);
    }

  } else {
    // Caso não existam gêneros cadastrados
    printf("Nenhum genero cadastrado.\n");
  }
}

// Função que mostra todos os gêneros assinados pelos usuários
// Percorre a árvore de assinaturas e, para cada assinatura,
// busca a forma correspondente e exibe seus gêneros
// truct assinatura {
//   char *CPF;
//   int cod_forma;
//   Data data_assinatura;
//   Data data_vencimento;
//   float valor;
//   Assinatura *dir;
//   Assinatura *esq;
// };
void mostrar_generos_assinados(Assinatura *r, Forma_assinatura *lista_formas) {

  int cod_forma;
  Forma_assinatura *forma;

  // Verifica se o nó atual da árvore existe
  if (r != NULL) {

    mostrar_generos_assinados(r->esq, lista_formas);

    cod_forma = r->cod_forma;
    forma = buscar_forma(lista_formas, cod_forma);
    // Verifica se a forma foi encontrada
    if (forma != NULL) {

      printf("\n----------------------------\n");
      printf("CPF do assinante: %s\n", r->CPF);
      printf("Generos assinados:\n");

      mostrar_generos(forma->lista_generos_assinados);
    }
    // Percorre a subárvore da direita
    mostrar_generos_assinados(r->dir, lista_formas);
  }
}

// Função que mostra todos os livros de um determinado gênero
void mostrar_livros_por_genero(Lista_generos *L, int cod) {

  int i = 0, achou = 0;

  // Percorre a lista de gêneros
  while (i < L->quant && achou == 0) {

    // Se encontrou o gênero
    if (L->generos[i].cod_genero == cod) {

      // Chama a função correta (que reinicia o contador)
      mostrar_livros(L->generos[i].end_livro);

      achou = 1;
    }

    i++;
  }

  // Caso não encontre o gênero
  if (!achou) {
    printf("Genero nao encontrado!\n");
  }
}

// Função recursiva para buscar CPF na árvore
// e mostrar a data de vencimento
void mostrar_vencimento(Assinatura *raiz, char *cpf) {

  if (raiz != NULL) {

    // Verifica se encontrou o CPF
    if (strcmp(raiz->CPF, cpf) == 0) {

      printf("\nCPF: %s\n", raiz->CPF);
      printf("Data de vencimento:\n");
      printf("dia : %d \n", raiz->data_vencimento.dia);
      printf("mês : %d \n", raiz->data_vencimento.mes);
      printf("ano : %d \n", raiz->data_vencimento.ano);
    }
    // Percorre subárvore esquerda
    mostrar_vencimento(raiz->esq, cpf);

    // Percorre subárvore direita
    mostrar_vencimento(raiz->dir, cpf);
  }
}
// ------------------------------------------------------------
// xiv) Remover uma assinatura dado o CPF do assinante,
// mas a assinatura só pode ser removida caso ela esteja vencida

// ----------------------------------------------------------------------
// Função que verifica se a assinatura está vencida
int verificar_vencimento(Data vencimento) {

  int vencido = 0; // assume que não está vencida

  Data atual;

  // pega data atual do sistema
  time_t agora = time(NULL);
  struct tm *info = localtime(&agora);

  // converte data do sistema para struct Data
  atual.dia = info->tm_mday;
  atual.mes = info->tm_mon + 1;     // meses vão de 0 a 11
  atual.ano = info->tm_year + 1900; // anos começam em 1900

  // compara ano primeiro (regra mais forte)
  if (atual.ano > vencimento.ano) {
    vencido = 1;

  } else if (atual.ano == vencimento.ano) {

    // se ano igual, compara mês
    if (atual.mes > vencimento.mes) {
      vencido = 1;

    } else if (atual.mes == vencimento.mes) {

      // se mês igual, compara dia
      if (atual.dia > vencimento.dia) {
        vencido = 1;
      }
    }
  }

  return vencido; // 1 = vencido, 0 = não vencido
}

// ----------------------------------------------------------------------
// Verifica se o nó é folha (não tem filhos)
int ehfolha(Assinatura *r) {

  int folha;

  if (r->dir == NULL && r->esq == NULL) {
    folha = 1; // é folha
  } else {
    folha = 0; // não é folha
  }

  return folha;
}

// ----------------------------------------------------------------------
// Retorna o menor elemento da subárvore direita (sucessor em ordem)
Assinatura *menor_dir(Assinatura *raiz) {

  Assinatura *menor = NULL;

  if (raiz != NULL) {

    menor = raiz;

    // percorre até o elemento mais à esquerda
    while (menor->esq != NULL) {
      menor = menor->esq;
    }
  }

  return menor;
}

// ----------------------------------------------------------------------
// Verifica se o nó possui apenas um filho
Assinatura *so_um_filho(Assinatura *raiz) {

  Assinatura *end_filho;

  // apenas filho esquerdo
  if (raiz->dir == NULL && raiz->esq != NULL) {
    end_filho = raiz->esq;

    // apenas filho direito
  } else if (raiz->dir != NULL && raiz->esq == NULL) {
    end_filho = raiz->dir;

  } else {
    end_filho = NULL; // zero ou dois filhos
  }

  return end_filho;
}

// ----------------------------------------------------------------------
// Função auxiliar para remoção na árvore de assinaturas (BST)
int remover_auxiliar(Assinatura **raiz, char *cpf) {

  int remover = 1;

  if ((*raiz) != NULL) {

    Assinatura *aux, *end_filho;

    // encontrou o nó a ser removido
    if (strcmp((*raiz)->CPF, cpf) == 0) {

      remover = 1;

      // ---------------- CASO 1: nó folha ----------------
      if (ehfolha((*raiz)) == 1) {

        aux = (*raiz);
        free(aux->CPF);
        (*raiz) = NULL;
        free(aux);

        // ---------------- CASO 2: um filho ----------------
      } else if ((end_filho = so_um_filho((*raiz))) != NULL) {

        aux = (*raiz);
        free(aux->CPF);
        (*raiz) = end_filho;
        free(aux);

        // ---------------- CASO 3: dois filhos ----------------
      } else {

        // pega sucessor (menor da subárvore direita)
        end_filho = menor_dir((*raiz)->dir);

        if (end_filho != NULL) {

          // copia dados do sucessor para o nó atual
          (*raiz)->cod_forma = end_filho->cod_forma;
          strcpy((*raiz)->CPF, end_filho->CPF);
          (*raiz)->data_assinatura = end_filho->data_assinatura;
          (*raiz)->data_vencimento = end_filho->data_vencimento;
          (*raiz)->valor = end_filho->valor;

          // remove o nó duplicado recursivamente
          remover = remover_auxiliar(&((*raiz)->dir), end_filho->CPF);

        } else {
          remover = 0;
        }
      }

      // busca na esquerda
    } else if (strcmp(cpf, (*raiz)->CPF) < 0) {
      remover = remover_auxiliar(&((*raiz)->esq), cpf);

      // busca na direita
    } else {
      remover = remover_auxiliar(&((*raiz)->dir), cpf);
    }

  } else {
    remover = 0; // não encontrou
  }
  if (remover && (*raiz) != NULL) {
    // se removel e a raiz não for nula ou seja não removel o ultimo elemento,
    // atualiza a altura e faz o balanceamento
    (*raiz)->altura = 1 + maior(atualizar_altura_assinatura((*raiz)->esq),
                                atualizar_altura_assinatura((*raiz)->dir));

    balancear_assinatura(raiz);
  }

  return remover;
}

// ----------------------------------------------------------------------
// Função principal: remove assinatura somente se estiver vencida
int remover_assinatura(Assinatura **raiz, char *cpf) {

  Assinatura *ASS;
  int sucesso = 1;

  // verifica se árvore não está vazia
  if ((*raiz) != NULL) {

    // busca assinatura pelo CPF
    ASS = buscar_assinaturas((*raiz), cpf);

    if (ASS != NULL) {

      // só remove se estiver vencida
      if (verificar_vencimento(ASS->data_vencimento) == 1) {

        sucesso = remover_auxiliar(&(*raiz), cpf);

      } else {
        sucesso = 0; // ainda não venceu
      }

    } else {
      sucesso = 0; // CPF não encontrado
    }

  } else {
    sucesso = 0; // árvore vazia
  }

  return sucesso;
}

// ------------------------------------------------------------

// ------------------------------------------------------------
// xv) Remover um assinante pelo CPF
// Só remove se NÃO houver assinatura ativa

// ----------------------------------------------------------------------
// Verifica se o nó é folha (não tem filhos)
int ehfolha_assinante(Usuario *r) {

  int folha;

  // Se não tem filho à esquerda nem à direita
  if (r->dir == NULL && r->esq == NULL) {
    folha = 1; // é folha
  } else {
    folha = 0; // não é folha
  }

  return folha;
}

// ----------------------------------------------------------------------
// Verifica se o nó tem apenas um filho
// Retorna o endereço do filho (se existir)
Usuario *so_um_filho_assinante(Usuario *raiz) {

  Usuario *end_filho;

  // Apenas filho à esquerda
  if (raiz->dir == NULL && raiz->esq != NULL) {
    end_filho = raiz->esq;

    // Apenas filho à direita
  } else if (raiz->dir != NULL && raiz->esq == NULL) {
    end_filho = raiz->dir;

    // Tem dois filhos ou nenhum
  } else {
    end_filho = NULL;
  }

  return end_filho;
}

// ----------------------------------------------------------------------
// Busca o menor elemento da subárvore direita
// (usado no caso de remoção com dois filhos)
Usuario *menor_dir_assinante(Usuario *raiz) {

  Usuario *menor = NULL;

  if (raiz != NULL) {

    menor = raiz;

    // Vai o mais à esquerda possível
    while (menor->esq != NULL) {
      menor = menor->esq;
    }
  }

  return menor;
}

// ----------------------------------------------------------------------
// Função auxiliar recursiva para remover na árvore (BST)
int remover_auxiliar_assinante(Usuario **raiz, char *cpf) {

  int remover = 1;

  // Se a árvore não está vazia
  if ((*raiz) != NULL) {

    Usuario *aux, *end_filho;

    // Encontrou o nó a ser removido
    if (strcmp((*raiz)->CPF, cpf) == 0) {

      remover = 1;

      // ---------------- CASO 1: Nó folha ----------------
      if (ehfolha_assinante((*raiz)) == 1) {

        aux = (*raiz);
        free(aux->CPF);
        free(aux->nome);
        free(aux->endereco);
        (*raiz) = NULL; // remove o nó
        free(aux);      // libera memória

        // ---------------- CASO 2: Um filho ----------------
      } else if ((end_filho = so_um_filho_assinante((*raiz))) != NULL) {

        aux = (*raiz);
        (*raiz) = end_filho; // conecta o filho no lugar do nó
        free(aux->CPF);
        free(aux->nome);
        free(aux->endereco);
        free(aux);

        // ---------------- CASO 3: Dois filhos ----------------
      } else {

        // Busca o menor da subárvore direita (sucessor)
        end_filho = menor_dir_assinante((*raiz)->dir);

        if (end_filho != NULL) {

          // Copia os dados do sucessor para o nó atual
          strcpy((*raiz)->CPF, end_filho->CPF);
          strcpy((*raiz)->endereco, end_filho->endereco);
          strcpy((*raiz)->nome, end_filho->nome);
          (*raiz)->data_nascimento = end_filho->data_nascimento;

          // Remove o sucessor (recursivamente)
          remover = remover_auxiliar_assinante(&((*raiz)->dir), end_filho->CPF);
        } else {
          remover = 0;
        }
      }

      // Se o CPF procurado é menor → vai para esquerda
    } else if (strcmp(cpf, (*raiz)->CPF) < 0) {

      remover = remover_auxiliar_assinante(&((*raiz)->esq), cpf);

      // Se é maior → vai para direita
    } else {

      remover = remover_auxiliar_assinante(&((*raiz)->dir), cpf);
    }

  } else {
    remover = 0; // não encontrou
  }
  if (remover && (*raiz) != NULL) {
    // se removel e a raiz não for nula ou seja não removel o ultimo elemento,
    // atualiza a altura e faz o balanceamento
    (*raiz)->altura = 1 + maior(atualizar_altura_usuario((*raiz)->esq),
                                atualizar_altura_usuario((*raiz)->dir));

    balancear_usuario(raiz);
  }

  return remover;
}

// ----------------------------------------------------------------------
// Função principal de remoção (regra do sistema)
int remover_assinante(Usuario **raiz, Assinatura *r, char *cpf) {

  int sucesso = 1;

  // Verifica se a árvore não está vazia
  if ((*raiz) != NULL) {

    // REGRA IMPORTANTE:
    // Só remove se NÃO houver assinatura ativa
    if (buscar_assinaturas(r, cpf) == NULL) {

      // Pode remover
      sucesso = remover_auxiliar_assinante(&(*raiz), cpf);

    } else {
      // Não pode remover (tem assinatura ativa)
      sucesso = 0;
    }

  } else {
    sucesso = 0;
  }

  return sucesso;
}

// ------------------------------------------------------------
// Função para alocar uma estrutura Data
// Usada para evitar erro de variável não inicializada
Data *alocar_data(Data *date) {

  // Aloca memória para Data
  date = (Data *)malloc(sizeof(Data));

  return date;
}







// função que vai inserir determinada quantidade de livros e vai marca o tempo dessas inserções 
void teste_insercao_questao3a() {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║           QUESTÃO 3a: TEMPO DE INSERÇÃO                   ║\n");
    printf("║        (Medindo inserção de livros na árvore)             ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    int quantidades[] = {100, 500, 1000, 5000, 10000};
    int num_testes = 5;
    
    printf("┌────────────┬──────────────────┬──────────────────┐\n");
    printf("│ Quantidade │   Tempo (seg)    │   Tempo (ms)     │\n");
    printf("├────────────┼──────────────────┼──────────────────┤\n");
    
    for(int t = 0; t < num_testes; t++) {
        int quantidade = quantidades[t];
        
        Livro *Raiz_liv = NULL;
        
        // MEDIR TEMPO
        clock_t tempo_inicio = clock();
        
        for(int i = 0; i < quantidade; i++) {
            Livro *livro = criar_livro(
                1000 + i,
                "Livro Teste",
                "Autor Teste",
                "Editora Teste",
                1,
                2024 - (i % 10)
            );
            
            Cadastrar_Livros(&Raiz_liv, livro);
        }
        
        clock_t tempo_fim = clock();
        
        double tempo_segundos = (double)(tempo_fim - tempo_inicio) / CLOCKS_PER_SEC;
        double tempo_milissegundos = tempo_segundos * 1000;
        
        printf("│ %10d │ %16.6f │ %16.3f │\n", 
               quantidade, tempo_segundos, tempo_milissegundos);
    }
    
    printf("└────────────┴──────────────────┴──────────────────┘\n");
    printf("\n");
}
 
// ============================================================
// QUESTÃO 3b: TESTE DE BUSCA
// ============================================================
//  função que vai buscar 10 livro e marcar o tempo que vai demorar o tempo de busca
void teste_busca_questao3b() {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║             QUESTÃO 3b: TEMPO DE BUSCA                    ║\n");
    printf("║      (Buscando 10 livros em árvore com 5000 livros)       ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    printf("Criando árvore com 5000 livros...\n");
    fflush(stdout);
    
    Livro *Raiz_liv = NULL;
    
    for(int i = 0; i < 5000; i++) {
        Livro *livro = criar_livro(
            2000 + i,
            "Livro Teste",
            "Autor Teste",
            "Editora Teste",
            1,
            2024 - (i % 10)
        );
        Cadastrar_Livros(&Raiz_liv, livro);
    }
    
    printf("✓ Árvore criada!\n");
    printf("✓ Iniciando buscas...\n");
    printf("\n");
    
    int isbns_para_buscar[] = {2000, 2100, 2200, 2300, 2400, 2500, 2600, 2700, 2800, 2900};
    
    const int NUM_REPETICOES = 30;
    double tempos[NUM_REPETICOES];
    double soma_tempos = 0.0;
    double tempo_minimo = 999999.0;
    double tempo_maximo = 0.0;
    
    printf("┌────────────┬──────────────────┬──────────────────┐\n");
    printf("│ Repetição  │   Tempo (seg)    │   Tempo (µs)     │\n");
    printf("├────────────┼──────────────────┼──────────────────┤\n");
    
    for(int rep = 0; rep < NUM_REPETICOES; rep++) {
        
        clock_t tempo_inicio = clock();
        
        for(int i = 0; i < 10; i++) {
            buscar_livros(Raiz_liv, isbns_para_buscar[i]);
        }
        
        clock_t tempo_fim = clock();
        
        double tempo_segundos = (double)(tempo_fim - tempo_inicio) / CLOCKS_PER_SEC;
        double tempo_microssegundos = tempo_segundos * 1000000;
        
        tempos[rep] = tempo_segundos;
        soma_tempos += tempo_segundos;
        
        if(tempo_segundos < tempo_minimo) tempo_minimo = tempo_segundos;
        if(tempo_segundos > tempo_maximo) tempo_maximo = tempo_segundos;
        
        printf("│ %10d │ %16.6f │ %16.1f │\n", 
               rep + 1, tempo_segundos, tempo_microssegundos);
    }
    
    printf("├────────────┼──────────────────┼──────────────────┤\n");
    
    double media = soma_tempos / NUM_REPETICOES;
    double media_us = media * 1000000;
    
    printf("│   MÉDIA    │ %16.6f │ %16.1f │\n", media, media_us);
    
    printf("├────────────┼──────────────────┼──────────────────┤\n");
    printf("│ MÍNIMO     │ %16.6f │ %16.1f │\n", 
           tempo_minimo, tempo_minimo * 1000000);
    printf("│ MÁXIMO     │ %16.6f │ %16.1f │\n", 
           tempo_maximo, tempo_maximo * 1000000);
    printf("└────────────┴──────────────────┴──────────────────┘\n");
    printf("\n");
    
    double soma_desvios = 0.0;
    for(int i = 0; i < NUM_REPETICOES; i++) {
        double desvio = tempos[i] - media;
        soma_desvios += desvio * desvio;
    }
    double desvio_padrao = sqrt(soma_desvios / NUM_REPETICOES);
    
    printf("Desvio Padrão: %.6f segundos\n", desvio_padrao);
    printf("Desvio Padrão: %.1f microssegundos\n\n", desvio_padrao * 1000000);
}
 
// ============================================================
// QUESTÃO 3: EXECUTAR AMBOS OS TESTES
// ============================================================
//  função que chamar as função e inserir e de buscar 
void executar_testes_questao3() {
    printf("\n");
    printf("════════════════════════════════════════════════════════════\n");
    printf("║                                                            ║\n");
    printf("║         QUESTÃO 3: TESTES DE PERFORMANCE                 ║\n");
    printf("║     Inserção e Busca em Estruturas de Dados              ║\n");
    printf("║                                                            ║\n");
    printf("════════════════════════════════════════════════════════════\n");
    
    teste_insercao_questao3a();
    printf("\nProcessando testes de busca...\n");
    teste_busca_questao3b();
    
    printf("════════════════════════════════════════════════════════════\n");
    printf("║ TESTES CONCLUÍDOS COM SUCESSO!                           ║\n");
    printf("════════════════════════════════════════════════════════════\n");
    printf("\n");
}

// ------------------------------------------------------------