#ifndef CLUBE
#define CLUBE

# define MAX 100

typedef struct assinatura Assinatura; 

typedef struct usuario Usuario ;

typedef struct genero Genero; 

typedef  struct forma_assinatura Forma_assinatura;

typedef struct livro Livro ; 

typedef struct data Data ; 

typedef struct lista_generos Lista_generos;






// corrigir erros de logicas que ta tendo no codigo 

Data *alocar_data(Data*);
// ------------------------------------------------------------
// i) Cadastrar Assinantes:
void ler_dados_usuario(char *, char *, char *, Data **);

Usuario *buscar_usuario(Usuario *, char * );

int verificar_cpf(char *);

Usuario *criar_usuario(char *, char *, char*, Data*);

int cadastrar_assinantes(Usuario **, Usuario *);

// ------------------------------------------------------------
// funções que precisa para se tornar uma arvore avl 
int fator_balanceamento_usuario(Usuario *);
void balancear_usuario(Usuario **);
int  atualizar_altura_usuario(Usuario *);
void rotacao_esq_usuario(Usuario **);
void rotacao_dir_usuario(Usuario **);
int maior(int , int );
// ------------------------------------------------------------

// ------------------------------------------------------------


// ------------------------------------------------------------
// ii) Cadastrar Formas de Assinatura:

int ler_dados_forma(int *, int *,Lista_generos **lista,Lista_generos *r,char *, float *, float *, Forma_assinatura *);

Forma_assinatura* buscar_forma(Forma_assinatura *, int);

Forma_assinatura *criar_forma(int, int, Lista_generos *, char *, float, float);

int cadastrar_forma(Forma_assinatura **, Lista_generos *);
// ------------------------------------------------------------





// ------------------------------------------------------------

// iii) Cadastrar Assinaturas: 
int ler_dados_assinatura(char *, int *,Data **, Data **, float *,Usuario*, Forma_assinatura *);


Assinatura *criar_assinatura(char *,int, Data*, Data*, float );

Assinatura* buscar_assinaturas(Assinatura *, char *);

int cadastra_assinatura(Assinatura **, Assinatura *);




// funções que precisa para se tornar uma arvore avl 
int fator_balanceamento_assinatura(Assinatura *);
void balancear_assinatura(Assinatura **);
int  atualizar_altura_assinatura(Assinatura *);
void rotacao_esq_assinatura(Assinatura **);
void rotacao_dir_assinatura(Assinatura **);
// ------------------------------------------------------------




// ------------------------------------------------------------


// ------------------------------------------------------------
// iv) Cadastrar Gêneros: 

  Lista_generos* iniciar_lista(Lista_generos *);
  int buscar_genero(Lista_generos *, int );
  int ler_dados_generos(char *, int *, Lista_generos *);
  Genero criar_genero(int , Livro *);
  int verificar_quantidade_generos(Lista_generos *);

  int verificar_nome_genero(Lista_generos *, char *);

  void organizar_lista_generos(Lista_generos **);

  int cadastra_genero(Lista_generos**, int , char*);





// ------------------------------------------------------------




// ------------------------------------------------------------
// v) Cadastrar Livros
Livro *criar_livro(int,char *,char *,char *, int,int);

int buscar_livros(Livro *,int );

void ler_dados_livro(int*,char *,char *,char *, int*,int*,int *, Livro*);

int Cadastrar_Livros(Livro **, Livro *);


int cadastra_livro_genero(Livro * , int , Lista_generos **);






// funções que precisa para se tornar uma arvore avl 
int fator_balanceamento_livro(Livro *);
void balancear_livro(Livro **);
int  atualizar_altura_livro(Livro *);
void rotacao_esq_livro(Livro **);
void rotacao_dir_livro(Livro **);
// ------------------------------------------------------------

// ------------------------------------------------------------
// vi) Mostrar todos assinantes cadastrados
void mostrar_usuarios(Usuario *);
// ------------------------------------------------------------


// ------------------------------------------------------------
// vii) Mostrar todas as assinaturas cadastradas
void mostrar_assinaturas(Assinatura *);
// ------------------------------------------------------------


// ------------------------------------------------------------
// viii) Mostrar assinaturas de uma determinada forma
void mostrar_assinaturas_por_forma(Assinatura *, int);
// ------------------------------------------------------------


// ------------------------------------------------------------
// ix) Mostrar todas as formas cadastradas
void mostrar_formas(Forma_assinatura *);
// ------------------------------------------------------------


// ------------------------------------------------------------
// x) Mostrar todos os gêneros cadastrados
void mostrar_generos(Lista_generos *);
// ------------------------------------------------------------


// ------------------------------------------------------------
// xi) Mostrar todos os gêneros assinados
Forma_assinatura *buscar_forma_no(Forma_assinatura *, int);

void mostrar_generos_assinados(Assinatura *, Forma_assinatura *);
// ------------------------------------------------------------


// ------------------------------------------------------------
// xii) Mostrar todos os livros de um determinado gênero
void mostrar_livros_por_genero(Lista_generos *, int);
void mostrar_livros(Livro * );
// ------------------------------------------------------------


// ------------------------------------------------------------
// xiii) Mostrar data de vencimento da assinatura pelo CPF
void mostrar_vencimento(Assinatura *, char *);
// ------------------------------------------------------------



// ------------------------------------------------------------
// xiv)Remover uma assinatura dado o CPF do assinante, mas a assinatura só pode ser removida caso ela
// esteja vencida
int ehfolha(Assinatura *);
Assinatura * so_um_filho(Assinatura *);
Assinatura *menor_dir(Assinatura *);
int verificar_vencimento(Data );
int remover_auxiliar(Assinatura **, char *);
int remover_assinatura(Assinatura **, char *);



// ------------------------------------------------------------



// ------------------------------------------------------------
// xv) Remover um assinante pelo CPF do assinante, remover somente se o assinante não tenha alguma
// assinatura ativa. 
int ehfolha_assinante(Usuario *);
Usuario * so_um_filho_assinante(Usuario *);
Usuario *menor_dir_assinante(Usuario *);
int remover_auxiliar_assinante(Usuario **, char *);
int remover_assinante(Usuario **,Assinatura *, char *);









// ------------------------------------------------------------
void executar_testes_questao3();
void teste_insercao_questao3a();
void teste_busca_questao3b();
#endif