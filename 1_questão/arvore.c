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
  char generos[10][50];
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
void ler_dados_forma(int *cod, int *num_livros, int *num_generos,
                     char generos[][50], char **tipo, float *valor_mes,
                     float *valor_ano) {

  int i;

  printf("Codigo da forma: ");
  scanf("%d", cod);

  printf("Quantidade de livros mensais: ");
  scanf("%d", num_livros);

  printf("Quantidade de generos: ");
  scanf("%d", num_generos);

  // ⚠️ Validação simples (evita estourar o vetor)
  if (*num_generos > 10) {
    printf("Maximo de 10 generos permitido.\n");
    *num_generos = 10;
  }

  // Leitura dos gêneros
  for (i = 0; i < *num_generos; i++) {
    printf("Digite o genero %d: ", i + 1);
    scanf("%49s", generos[i]); // evita overflow
  }

  // Aloca memória para tipo (encadernação)
  *tipo = (char *)malloc(30 * sizeof(char));

  printf("Tipo de encadernacao: ");
  scanf("%29s", *tipo); // evita overflow

  printf("Valor mensal: ");
  scanf("%f", valor_mes);

  printf("Valor anual: ");
  scanf("%f", valor_ano);
}

// Função que verifica se já existe uma forma com o código informado
int buscar_forma(Forma_assinatura *lista, int cod) {
 int achou =0;
  while (lista != NULL) {
    if (lista->cod_forma == cod) {
      achou=1; // achou
    }
    lista = lista->prox;
  }

  return achou; // não achou
}

// Cria um novo nó de forma de assinatura
Forma_assinatura *criar_forma(int cod, int num_livros, int num_generos,
                              char generos[][50], char *tipo, float valor_mes,
                              float valor_ano) {

  Forma_assinatura *novo;
  int i;

  novo = (Forma_assinatura *)malloc(sizeof(Forma_assinatura));

  if (novo == NULL) {
    printf("Erro de alocacao!\n");
    return NULL;
  }

  novo->cod_forma = cod;
  novo->num_livros = num_livros;
  novo->num_generos = num_generos;

  // Copia os gêneros
  for (i = 0; i < num_generos; i++) {
    strcpy(novo->generos[i], generos[i]);
  }

  novo->tipo = tipo; // já está alocado
  novo->valor_mes = valor_mes;
  novo->valor_ano = valor_ano;

  novo->prox = NULL;

  return novo;
}

// Função principal para cadastrar forma de assinatura
void cadastrar_forma(Forma_assinatura **lista, Genero generos[],
                     int qtdGeneros) {

  int cod, num_livros, num_generos;
  float valor_mes, valor_ano;

  char *tipo_ptr;
  char generos_escolhidos[10][50];

  // ✔ Verifica se há gêneros cadastrados (exigência do enunciado)
  if (qtdGeneros <= 0) {
    printf("Cadastre pelo menos um genero antes.\n");
    return;
  }

  // Lê os dados
  ler_dados_forma(&cod, &num_livros, &num_generos, generos_escolhidos,
                  &tipo_ptr, &valor_mes, &valor_ano);

  // ✔ Verifica duplicidade
  if (buscar_forma(*lista, cod)) {
    printf("Codigo ja existente.\n");
    free(tipo_ptr); // evita vazamento de memória
    return;
  }

  Forma_assinatura *novo;

  novo = criar_forma(cod, num_livros, num_generos, generos_escolhidos, tipo_ptr,
                     valor_mes, valor_ano);

  if (novo == NULL) {
    free(tipo_ptr);
    return;
  }

  // ✔ Insere no início da lista
  novo->prox = *lista;
  *lista = novo;

  printf("Forma cadastrada com sucesso!\n");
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

  if (buscar_usuario(user, cpf) != 1) {
    printf("CPF do usuario informado não existe em assinates!!!!\n");
    sucesso = 0;

  } else {
    printf("Codigo da forma: ");
    scanf("%d", cod);

    if (buscar_forma(forma_ass, *cod) != 1) {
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
  nova->CPF = strcpy(nova->CPF, cpf);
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

int buscar_assinaturas(Assinatura *raiz, char *cpf) {
  int achou = 0;

  if (raiz != NULL) {

    if (strcmp(raiz->CPF, cpf) == 0) {
      achou = 1;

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
  if (buscar_assinaturas(*Raiz, nova->CPF) != 1) {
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
void iniciar_lista(Lista_generos **L) {
  *L = (Lista_generos *)malloc(sizeof(Lista_generos));
  (*L)->quant = 0;
}
// função que vai buscar genero e devolver o sua posição no vertor, se não achar
// devolve -1
int buscar_genero(Lista_generos *L, int cod) {
  int achou = -1, i = 0, parar = 0;

  while (i <= L->quant && parar == 0) {

    if (L->generos[i].cod_genero == cod) {
      achou = i;
      parar = 1;
    }
  }

  return achou;
}
// função que vai verificar se o nome que o usuario esta dando para um genero,
// se ele ja exixte
int verificar_nome_genero(Lista_generos *L, char *nome) {

  int i = 0, achou = 0;

  while (i <= L->quant && achou == 0) {

    if (strcmp(L->generos[i].nome, nome) == 0) {
      achou = 1;

    } else {
      i++;
    }
  }

  return achou;
}
// função que vai ler o nome do genero que o usuario esta cadastrando e
// garantindo que esse genero ja possiu livros e que esse genero não tenha nome
// e nem que o nome seja repetifo
int ler_dados_generos(char *nome, int cod, Lista_generos *L) {
  int sucesso = -1, i;
  i = buscar_genero(L, cod);
  if (i >= 0 && L->generos[i].end_livro != NULL && L->generos[i].nome == NULL) {

    printf("Digite o nome do genero \n");
    scanf("%99[^\n]", nome);

    while (verificar_nome_genero(L, nome)) {

      printf("o nome do genero digitado ja existe, tente novamente\n");
      scanf("%99[^\n]", nome);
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
    (*L)->generos[i].nome = strcpy((*L)->generos[i].nome, nome);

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
      (*L)->quant++;
      (*L)->generos[(*L)->quant] = criar_genero(cod_genero, novo);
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
  }

  mostar_livros(l->esq, i++);
  mostar_livros(l->dir, i++);
}

// Função responsável por mostrar todos os gêneros cadastrados
// Percorre a lista estática (vetor) de gêneros utilizando um índice
void mostrar_generos(Lista_generos *l) {

  

  // Verifica se existe algum gênero cadastrado
  if (l->quant!=0) {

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

// Função que busca uma forma de assinatura na lista pelo código
Forma_assinatura *buscar_forma_no(Forma_assinatura *lista, int cod) {

  Forma_assinatura *aux = lista;

  // Percorre a lista até encontrar ou chegar no final
  while (aux != NULL && aux->cod_forma != cod) {
    aux = aux->prox;
  }

  return aux;
}

// Função que mostra todos os gêneros assinados pelos usuários
// Percorre a árvore de assinaturas e, para cada assinatura,
// busca a forma correspondente e exibe seus gêneros
void mostrar_generos_assinados(Assinatura *r, Forma_assinatura *lista_formas) {

  Forma_assinatura *forma;
  int i;

  // Verifica se o nó atual da árvore existe
  if (r != NULL) {

    // Percorre a subárvore da esquerda
    mostrar_generos_assinados(r->esq, lista_formas);

    // Busca a forma de assinatura correspondente ao código
    forma = buscar_forma(lista_formas, r->cod_forma);

    // Verifica se a forma foi encontrada
    if (forma != NULL) {

      printf("\n----------------------------\n");
      printf("CPF do assinante: %s\n", r->CPF);
      printf("Generos assinados:\n");

      // Percorre os gêneros da forma
      for (i = 0; i < forma->num_generos; i++) {
        printf("- %s\n", forma->generos[i]);
      }
    }

    // Percorre a subárvore da direita
    mostrar_generos_assinados(r->dir, lista_formas);
  }
}

// Função que mostra todos os livros de um determinado gênero
// Busca o gênero pelo código e, se encontrado,
// exibe os livros associados a ele
void mostrar_livros_por_genero(Lista_generos *L, int cod) {

  int i = 0, achou =0;

  while (i <= L->quant&&achou==0) {

    if (L->generos[i].cod_genero == cod) {
      mostar_livros(L->generos[i].end_livro, 1);
      achou =1;
      

    }
  }
}
// Função recursiva para buscar CPF na árvore
// e mostrar a data de vencimento
void mostrar_vencimento(Assinatura *raiz, char cpf[]) {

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


