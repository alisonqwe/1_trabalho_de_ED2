#include "arvore.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
struct data {

  int dia;
  int mes;
  int ano;
};
struct assinatura {
  char *CPF;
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
// função para buscar um usuario em uma arvore pelo o seu cpf para não permitir
// dois usuarios com o mesmo cpf

Usuario *buscar_usuario(Usuario *user, char *cpf) {

  Usuario *achou;
  achou = NULL;

  if (user != NULL) {

    if (strcmp(user->CPF, cpf) == 0) {
      achou = user;

    } else if (strcmp(cpf, user->CPF) < 0) {
      achou = buscar_usuario(user->esq, cpf);

    } else if (strcmp(cpf, user->CPF) > 0) {
      achou = buscar_usuario(user->dir, cpf);
    }
  }

  return achou;
}
// ISSO AQUI FAZ TUDO PARTE DA FUNÇÕA DE CADASTRA ASSINANTES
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
void ler_dados_usuario(char *cpf, char *nome, char *endereco, Data **data) {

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
  scanf("%d", &(*data)->dia);

  printf("Nascimento - mes: ");
  scanf("%d", &(*data)->mes);

  printf("Nascimento - ano: ");
  scanf("%d", &(*data)->ano);
}

// função para criar um novo objeto usuario
Usuario *criar_usuario(char *nome, char *cpf, char *endereco, Data *nasciento) {

  Usuario *user = (Usuario *)malloc(sizeof(Usuario));

  if (user != NULL) {
    user->CPF = (char *)malloc(strlen(cpf) + 1);
    user->nome = (char *)malloc(strlen(nome) + 1);
    user->endereco = (char *)malloc(strlen(endereco) + 1);

    strcpy(user->CPF, cpf);
    strcpy(user->nome, nome);
    strcpy(user->endereco, endereco);

    user->data_nascimento.dia = nasciento->dia;
    user->data_nascimento.mes = nasciento->mes;
    user->data_nascimento.ano = nasciento->ano;
    user->dir = NULL;
    user->esq = NULL;
  }

  return user;
}

// Função para cadastrar assinantes em uma árvore binária de busca (BST)
// A árvore é organizada pelo CPF (ordem alfabética via strcmp)
int cadastrar_assinantes(Usuario **raiz, Usuario *novo) {

  // Caso base: se a árvore estiver vazia, insere o novo usuário na raiz
  if (*raiz == NULL) {
    *raiz = novo;
    return 1; // sucesso na inserção
  }

  // Compara o CPF do novo usuário com o CPF do nó atual
  // Se for menor, deve ir para a subárvore esquerda
  if (strcmp(novo->CPF, (*raiz)->CPF) < 0) {
    return cadastrar_assinantes(&((*raiz)->esq), novo);
  }
  // Se for maior, deve ir para a subárvore direita
  else if (strcmp(novo->CPF, (*raiz)->CPF) > 0) {
    return cadastrar_assinantes(&((*raiz)->dir), novo);
  }
  // Se for igual, já existe um usuário com esse CPF
  else {
    return 0; // não permite cadastro duplicado
  }
}
// -----------------------------------------------------------------------------------------

// -----------------------------------------------------------------------------------------

// ii) Cadastrar Forma de Assinaturas

// Função responsável por ler os dados da forma de assinatura
int ler_dados_forma(int *cod, int *num_livros, Lista_generos **lista_generos,
                    Lista_generos *r, char *tipo, float *valor_mes,
                    float *valor_ano, Forma_assinatura *raiz) {

  int cod_genero, sucesso = 1;

  printf("Codigo da forma: ");
  scanf("%d", cod);

  if (buscar_forma(raiz, *cod) == NULL) {

    printf("Quantidade de livros mensais: ");
    scanf("%d", num_livros);

    *lista_generos = iniciar_lista((*lista_generos));

    printf("Quantidade de generos: ");
    scanf("%d", &(*lista_generos)->quant);

    if ((*lista_generos)->quant < r->quant) {

      for (int i = 0; i < (*lista_generos)->quant; i++) {
        printf("Digite codigo do genero %d: ", i + 1);
        scanf("%d", &cod_genero);

        while (buscar_genero(r, cod_genero) == -1) {
          printf(
              " codigo do genero digitado não encotrado, tente novamente %d: ",
              i + 1);
          scanf("%d", &cod_genero);
        }

        (*lista_generos)->generos[i] = r->generos[buscar_genero(r, cod_genero)];
      }

      printf("Tipo de encadernacao: ");
      scanf(" %99[^\n]", tipo);
      getchar();

      printf("Valor mensal: ");
      scanf("%f", valor_mes);

      printf("Valor anual: ");
      scanf("%f", valor_ano);

    } else {
      sucesso = 0;
    }

  } else {
    sucesso = 0;
  }

  return sucesso;
}

// Função que verifica se já existe uma forma com o código informado
Forma_assinatura *buscar_forma(Forma_assinatura *lista, int cod) {
  Forma_assinatura *forma;
  forma = NULL;
  while (lista != NULL) {
    if (lista->cod_forma == cod) {
      forma = lista;
    }
    lista = lista->prox;
  }

  return forma; // não achou
}

// Cria um novo nó de forma de assinatura
Forma_assinatura *criar_forma(int cod, int num_livros,
                              Lista_generos *lista_generos, char *tipo,
                              float valor_mes, float valor_ano) {

  Forma_assinatura *novo = (Forma_assinatura *)malloc(sizeof(Forma_assinatura));

  if (novo == NULL) {
    printf("Erro de alocacao!\n");
    return NULL;
  }

  novo->cod_forma = cod;
  novo->num_livros = num_livros;
  novo->lista_generos_assinados = lista_generos;
  novo->num_generos = lista_generos->quant;

  novo->tipo = (char *)malloc(strlen(tipo) + 1);

  novo->tipo = strcpy(novo->tipo, tipo);
  novo->valor_mes = valor_mes;
  novo->valor_ano = valor_ano;

  novo->prox = NULL;

  return novo;
}

// Função principal para cadastrar forma de assinatura
int cadastrar_forma(Forma_assinatura **lista, Lista_generos *raiz) {

  int cod, num_livros, sucesso = 1;
  float valor_mes, valor_ano;

  Lista_generos *lista_generos;
  lista_generos = NULL;

  char tipo[100];

  // ✔ Verifica se há gêneros cadastrados (exigência do enunciado)
  if (raiz->quant > 0) {

    if (ler_dados_forma(&cod, &num_livros, &lista_generos, raiz, tipo,
                        &valor_mes, &valor_ano, (*lista)) != 0) {
      Forma_assinatura *novo;
      novo = NULL;

      novo = criar_forma(cod, num_livros, lista_generos, tipo, valor_mes,
                         valor_ano);

      if (novo == NULL) {
        sucesso = 0;
      } else {
        // ✔ Insere no início da lista
        novo->prox = *lista;
        *lista = novo;
      }

    } else {
      sucesso = 0;
    }

  } else {
    sucesso = 0;
  }

  return sucesso;
}
// -----------------------------------------------------------------------------------------

// -----------------------------------------------------------------------------------------
// iii) Cadastrar Assinaturas:
// struct assinatura {
//   char *cpf;
//   int cod_forma;
//   Data data_assinatura;
//   Data data_vencimento;
//   float valor;
//   Assinatura *dir;
//   Assinatura *esq;
// };
int ler_dados_assinatura(char *cpf, int *cod, Data **data_assinatura,
                         Data **data_vencimento, float *valor, Usuario *user,
                         Forma_assinatura *forma_ass) {
  int sucesso = 1;
  printf("CPF: ");
  scanf("%11[^\n]", cpf);
  getchar();

  while (!verificar_cpf(cpf)) {
    printf("CPF invalido, tente novamente: ");
    scanf("%11[^\n]", cpf);
    getchar();
  }

  if (buscar_usuario(user, cpf) == NULL) {
    printf("CPF do usuario informado não existe em assinates!!!!\n");
    sucesso = 0;

  } else {
    printf("Codigo da forma: ");
    scanf("%d", cod);

    if (buscar_forma(forma_ass, *cod) == NULL) {
      printf("Usuario não possui uma lista de forma ainda!!!!\n");
      sucesso = 0;

    } else {
      printf("Digite a data de assinatura:\n");
      printf("assinatura - dia: ");
      scanf("%d", &(*data_assinatura)->dia);

      printf("assinatura - mes: ");
      scanf("%d", &(*data_assinatura)->mes);

      printf("assinatura - ano: ");
      scanf("%d", &(*data_assinatura)->ano);

      printf("Digite a data de vencimento:\n");
      printf(" vencimento- dia: ");
      scanf("%d", &(*data_vencimento)->dia);

      printf("vencimento - mes: ");
      scanf("%d", &(*data_vencimento)->mes);

      printf("vencimento - ano: ");
      scanf("%d", &(*data_vencimento)->ano);

      printf("Digite o valor : ");
      scanf("%f", valor);
    }
  }

  return sucesso;
}

Assinatura *criar_assinatura(char *cpf, int cod, Data *assinatura,
                             Data *vencimento, float valor) {
  Assinatura *nova = (Assinatura *)malloc(sizeof(Assinatura));
  nova->dir = NULL;
  nova->esq = NULL;
  nova->CPF = (char *)malloc(strlen(cpf) + 1);
  strcpy(nova->CPF, cpf);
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

Assinatura *buscar_assinaturas(Assinatura *raiz, char *cpf) {
  Assinatura *achou;
  achou = NULL;

  if (raiz != NULL) {

    if (strcmp(raiz->CPF, cpf) == 0) {
      achou = raiz;

    } else if (strcmp(cpf, raiz->CPF) < 0) {
      achou = buscar_assinaturas(raiz->esq, cpf);

    } else if (strcmp(cpf, raiz->CPF) > 0) {
      achou = buscar_assinaturas(raiz->dir, cpf);
    }
  }

  return achou;
}

int cadastra_assinatura(Assinatura **Raiz, Assinatura *nova) {

  int sucesso = 0;
  if (buscar_assinaturas(*Raiz, nova->CPF) == NULL) {
    if ((*Raiz) == NULL) {
      *Raiz = nova;
      sucesso = 1;

    } else if (strcmp(nova->CPF, (*Raiz)->CPF) < 0) {
      sucesso = cadastra_assinatura(&(*Raiz)->esq, nova);
    } else if (strcmp(nova->CPF, (*Raiz)->CPF) > 0) {
      sucesso = cadastra_assinatura(&(*Raiz)->dir, nova);

    } else {
      sucesso = 0;
    }
  }

  return sucesso;
}

// -----------------------------------------------------------------------------------------

// ------------------------------------------------------------
// iv) Cadastrar Gêneros:
Lista_generos *iniciar_lista(Lista_generos *L) {
  L = (Lista_generos *)malloc(sizeof(Lista_generos));
  L->quant = 0;

  return L;
}
// função que vai buscar genero e devolver o sua posição no vertor, se não achar
// devolve -1
int buscar_genero(Lista_generos *L, int cod) {
  int achou = -1, i = 0, parar = 0;

  while (i < L->quant && parar == 0) {

    if (L->generos[i].cod_genero == cod) {
      achou = i;
      parar = 1;
    }
    i++;
  }

  return achou;
}
// função que vai verificar se o nome que o usuario esta dando para um genero,
// se ele ja exixte
int verificar_nome_genero(Lista_generos *L, char *nome) {

  int i = 0, achou = 0;

  while (i < L->quant && achou == 0) {

    if (L->generos[i].nome != NULL && strcmp(L->generos[i].nome, nome) == 0) {
      achou = 1;

    } else {
      i++;
    }
  }

  return achou;
}
// função que vai ler o nome do genero que o usuario esta cadastrando e
// garantindo que esse genero ja possiu livros e que esse genero não tenha nome
// e nem que o nome seja repetido
int ler_dados_generos(char *nome, int *cod, Lista_generos *L) {
  int sucesso = -1, i;
  printf("Código do gênero: ");
  scanf("%d", cod);
  i = buscar_genero(L, *cod);
  if (i >= 0 && L->generos[i].end_livro != NULL && L->generos[i].nome == NULL) {

    printf("Digite o nome do genero \n");
    scanf(" %99[^\n]", nome);

    while (verificar_nome_genero(L, nome)) {

      printf("o nome do genero digitado ja existe, tente novamente\n");
      scanf(" %99[^\n]", nome);
    }

    sucesso = i;
  }

  return sucesso;
}

Genero criar_genero(int cod, Livro *L) {
  Genero G;
  G.nome = NULL;
  G.cod_genero = cod;
  G.end_livro = L;

  return G;
}
// função que vai organizar o vetor de genros com base no cod_genro
void organizar_lista_generos(Lista_generos **L) {

  for (int i = 0; i < (*L)->quant - 1; i++) {
    for (int k = 0; k < (*L)->quant - i - 1; k++) {

      if ((*L)->generos[k].cod_genero > (*L)->generos[k + 1].cod_genero) {

        Genero aux = (*L)->generos[k];
        (*L)->generos[k] = (*L)->generos[k + 1];
        (*L)->generos[k + 1] = aux;
      }
    }
  }
}
// função principal que vai cadastra o genero quando o usuario chamar no menu
int cadastra_genero(Lista_generos **L, int cod, char *nome) {

  int sucesso = -1, i;
  i = buscar_genero((*L), cod);

  if (i >= 0) {

    (*L)->generos[i].nome = (char *)malloc(strlen(nome) + 1);
    strcpy((*L)->generos[i].nome, nome);

    sucesso = 1;
  }

  return sucesso;
}

// ------------------------------------------------------------

// -----------------------------------------------------------------------------------------
// v) Cadastrar Livros:
// função que vai receber os dados que o usuario digitar
void ler_dados_livro(int *isbn, char *titulo, char *autor, char *editoria,
                     int *edicao, int *ano, int *cod_genero, Livro *L) {

  printf("ISBN: ");
  scanf("%d", isbn);
  getchar();

  while (buscar_livros(L, *isbn) == 1) {
    printf("ISBN digitado ja existe, tente novamnete \n ");
    scanf("%d", isbn);
    getchar();
  }

  printf("Titulo: ");
  scanf("%99[^\n]", titulo);
  getchar();

  printf("Autor: ");
  scanf("%99[^\n]", autor);
  getchar();

  printf("Editoria: ");
  scanf("%99[^\n]", editoria);
  getchar();

  printf("Edicao: ");
  scanf("%d", edicao);
  getchar();

  printf("Ano: ");
  scanf("%d", ano);
  getchar();

  printf("codigo do gereno desse livro: ");
  scanf("%d", cod_genero);

  getchar();
}
// função que vai buscar livros na arvore de livro para não permitir cadastro de
// livros repetidos
int buscar_livros(Livro *r, int isbn) {
  int achou = 0;

  if (r != NULL) {

    if (r->ISBN == isbn) {
      achou = 1;

    } else if (isbn < r->ISBN) {
      achou = buscar_livros(r->esq, isbn);

    } else if (isbn > r->ISBN) {
      achou = buscar_livros(r->dir, isbn);
    } else {
      achou = 0;
    }
  }

  return achou;
}
// função que vai criar o objeto usuario
Livro *criar_livro(int isbn, char *titulo, char *autor, char *editora,
                   int edicao, int ano) {

  Livro *novo = (Livro *)malloc(sizeof(Livro));

  novo->titulo = (char *)malloc(strlen(titulo) + 1);
  novo->autor = (char *)malloc(strlen(autor) + 1);
  novo->editora = (char *)malloc(strlen(editora) + 1);

  strcpy(novo->titulo, titulo);
  strcpy(novo->autor, autor);
  strcpy(novo->editora, editora);

  novo->ISBN = isbn;
  novo->edicao = edicao;
  novo->ano_publicacao = ano;
  novo->dir = NULL;
  novo->esq = NULL;

  return novo;
}
// função que vai adicionar o objeto livro na arvore de livros daquele genero
int Cadastrar_Livros(Livro **raiz, Livro *novo) {
  int sucesso = 0;
  if (buscar_livros(*raiz, novo->ISBN) != 1) {

    if ((*raiz) == NULL) {
      if (novo != NULL) {
        *raiz = novo;
        sucesso = 1;
      }
    } else if (novo->ISBN < (*raiz)->ISBN) {
      sucesso = Cadastrar_Livros(&((*raiz)->esq), novo);
    } else if (novo->ISBN > (*raiz)->ISBN) {
      sucesso = Cadastrar_Livros(&((*raiz)->dir), novo);
    } else {
      sucesso = 0;
    }
  }

  return sucesso;
}

int cadastra_livro_genero(Livro *novo, int cod_genero, Lista_generos **L) {

  int i = 0, sucesso = 0;

  i = buscar_genero(*L, cod_genero);

  if (i >= 0) {

    sucesso = Cadastrar_Livros(&((*L)->generos[i].end_livro), novo);

  } else {

    if ((*L)->quant < MAX) {

      (*L)->generos[(*L)->quant] = criar_genero(cod_genero, novo);
      (*L)->quant++;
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
void mostar_livros(Livro *l, int i) {

  if (l != NULL) {

    printf("\nDados do livro %d \n", i);
    printf("ISBN : %d", l->ISBN);
    printf("Titulo : %s", l->titulo);
    printf("Autor : %s", l->autor);
    printf("Editora : %s", l->editora);
    printf("Edição : %d", l->edicao);
    printf("Ano Publicação : %d", l->ano_publicacao);
    mostar_livros(l->esq, i + 1);
    mostar_livros(l->dir, i + 1);
  }
}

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
// Busca o gênero pelo código e, se encontrado,
// exibe os livros associados a ele
void mostrar_livros_por_genero(Lista_generos *L, int cod) {

  int i = 0, achou = 0;

  while (i < L->quant && achou == 0) {

    if (L->generos[i].cod_genero == cod) {
      mostar_livros(L->generos[i].end_livro, 1);
      achou = 1;
    }
    i++;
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
// xiv)Remover uma assinatura dado o CPF do assinante, mas a assinatura só pode
// ser removida caso ela esteja vencida
int verificar_vencimento(Data vencimento) {
  int vencido = 0;
  Data atual;
  time_t agora = time(NULL);
  struct tm *info = localtime(&agora);

  atual.dia = info->tm_mday;
  atual.mes = info->tm_mon + 1;     // meses vão de 0 a 11
  atual.ano = info->tm_year + 1900; // anos contam a partir de 1900

  if (atual.ano > vencimento.ano) {
    vencido = 1;

  } else if (atual.ano == vencimento.ano) {

    if (atual.mes > vencimento.mes) {
      vencido = 1;

    } else if (atual.mes == vencimento.mes) {
      if (atual.dia > vencimento.dia) {

        vencido = 1;
      }
    }
  }

  return vencido;
}
int ehfolha(Assinatura *r) {
  int folha;
  if (r->dir == NULL && r->esq == NULL) {
    folha = 1;

  } else {
    folha = 0;
  }

  return folha;
}
Assinatura *menor_dir(Assinatura *raiz) {
  Assinatura *menor;
  menor = NULL;

  if (raiz != NULL) {
    menor = raiz;

    while (menor->esq != NULL) {
      menor = menor->esq;
    }
  }

  return menor;
}
Assinatura *so_um_filho(Assinatura *raiz) {
  Assinatura *end_filho;

  if (raiz->dir == NULL && raiz->esq != NULL) {
    end_filho = raiz->esq;

  } else if (raiz->dir != NULL && raiz->esq == NULL) {
    end_filho = raiz->dir;

  } else {
    end_filho = NULL;
  }

  return end_filho;
}
int remover_auxiliar(Assinatura **raiz, char *cpf) {
  int remover = 1;
  if ((*raiz) != NULL) {

    Assinatura *aux, *end_filho;

    if (strcmp((*raiz)->CPF, cpf) == 0) {

      remover = 1;
      if (ehfolha((*raiz)) == 1) {
        aux = (*raiz);
        (*raiz) = NULL;
        free(aux);

      } else if (((end_filho = so_um_filho((*raiz))) != NULL)) {

        aux = (*raiz);
        (*raiz) = end_filho;
        free(aux);

      } else {
        end_filho = menor_dir((*raiz)->dir);
        if (end_filho != NULL) {

          (*raiz)->cod_forma = end_filho->cod_forma;
          strcpy((*raiz)->CPF, end_filho->CPF);
          (*raiz)->data_assinatura = end_filho->data_assinatura;
          (*raiz)->data_vencimento = end_filho->data_vencimento;
          (*raiz)->valor = end_filho->valor;
          remover = remover_auxiliar(&((*raiz)->dir), end_filho->CPF);

        } else {
          remover = 0;
        }
      }

    } else if (strcmp(cpf, (*raiz)->CPF) < 0) {
      remover = remover_auxiliar(&((*raiz)->esq), cpf);

    } else {
      remover = remover_auxiliar(&((*raiz)->dir), cpf);
    }

  } else {
    remover = 0;
  }

  return remover;
}
int remover_assinatura(Assinatura **raiz, char *cpf) {
  Assinatura *ASS;

  int sucesso = 1;

  if ((*raiz) != NULL) {

    ASS = buscar_assinaturas((*raiz), cpf);

    if (ASS != NULL) {
      if (verificar_vencimento(ASS->data_vencimento) == 1) {
        sucesso = remover_auxiliar(&(*raiz), cpf);

      } else {
        sucesso = 0;
      }

    } else {
      sucesso = 0;
    }

  } else {
    sucesso = 0;
  }

  return sucesso;
}
// ------------------------------------------------------------

// ------------------------------------------------------------
// xv) Remover um assinante pelo CPF do assinante, remover somente se o
// assinante não tenha alguma assinatura ativa.

int ehfolha_assinante(Usuario *r) {
  int folha;
  if (r->dir == NULL && r->esq == NULL) {
    folha = 1;
  } else {
    folha = 0;
  }

  return folha;
}

Usuario *so_um_filho_assinante(Usuario *raiz) {
  Usuario *end_filho;

  if (raiz->dir == NULL && raiz->esq != NULL) {
    end_filho = raiz->esq;

  } else if (raiz->dir != NULL && raiz->esq == NULL) {
    end_filho = raiz->dir;

  } else {
    end_filho = NULL;
  }

  return end_filho;
}
Usuario *menor_dir_assinante(Usuario *raiz) {
  Usuario *menor;
  menor = NULL;

  if (raiz != NULL) {
    menor = raiz;

    while (menor->esq != NULL) {
      menor = menor->esq;
    }
  }

  return menor;
}

int remover_auxiliar_assinante(Usuario **raiz, char *cpf) {

  int remover = 1;
  if ((*raiz) != NULL) {

    Usuario *aux, *end_filho;

    if (strcmp((*raiz)->CPF, cpf) == 0) {

      remover = 1;
      if (ehfolha_assinante((*raiz)) == 1) {
        aux = (*raiz);
        (*raiz) = NULL;
        free(aux);

      } else if (((end_filho = so_um_filho_assinante((*raiz))) != NULL)) {

        aux = (*raiz);
        (*raiz) = end_filho;
        free(aux);

      } else {
        end_filho = menor_dir_assinante((*raiz)->dir);
        if (end_filho != NULL) {

          strcpy((*raiz)->CPF, end_filho->CPF);
          strcpy((*raiz)->endereco, end_filho->endereco);
          strcpy((*raiz)->nome, end_filho->nome);
          (*raiz)->data_nascimento = end_filho->data_nascimento;
          remover = remover_auxiliar_assinante(&((*raiz)->dir), end_filho->CPF);

        } else {
          remover = 0;
        }
      }

    } else if (strcmp(cpf, (*raiz)->CPF) < 0) {
      remover = remover_auxiliar_assinante(&((*raiz)->esq), cpf);

    } else {
      remover = remover_auxiliar_assinante(&((*raiz)->dir), cpf);
    }

  } else {
    remover = 0;
  }

  return remover;
}

int remover_assinante(Usuario **raiz, Assinatura *r, char *cpf) {

  int sucesso = 1;

  if ((*raiz) != NULL) {

    if (buscar_assinaturas(r, cpf) == NULL) {

      sucesso = remover_auxiliar_assinante(&(*raiz), cpf);

    } else {
      sucesso = 0;
    }

  } else {
    sucesso = 0;
  }

  return sucesso;
}

// ------------------------------------------------------------

// função que vai alocar data, pois no menu, dar erro de variavel
// ------------------------------------------------------------
Data *alocar_data(Data *date) {
  date = (Data *)malloc(sizeof(Data));

  return date;
}

// ------------------------------------------------------------
