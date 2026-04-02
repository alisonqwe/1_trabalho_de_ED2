#ifndef ARVORE
#define ARVORE


typedef struct assinatura Assinatura; 

typedef struct usuario Usuario ;

typedef struct genero Genero; 

typedef  struct forma_assinatura Forma_assinatura;

typedef struct livro Livro ; 

typedef struct data Data ; 






// i) Cadastrar Assinantes:
// ------------------------------------------------------------
void ler_dados_usuario(char *, char *, char *, Data *);

int buscar_usuario(Usuario *, char * );

int verificar_cpf(char *);

Usuario *criar_usuario(char *, char *, char*, Data*);

int cadastra_assinates(Usuario **, Usuario *);
// ------------------------------------------------------------



// v) Cadastrar Livros:
// ------------------------------------------------------------
Livro *criar_livro(int,char *,char *,char *, int,int);

int buscar_livros(Livro *,int );

void ler_dados_livro(int*,char *,char *,char *, int*,int*);

int Cadastrar_Livros(Livro **, Livro *);

// ------------------------------------------------------------



// vi) Mostrar todos assinantes cadastrados
// ------------------------------------------------------------
void mostrar_usuarios(Usuario *);
// ------------------------------------------------------------

// vii) Mostrar todas as assinaturas cadastradas
// ------------------------------------------------------------
void mostrar_assinaturas(Assinatura *);
// ------------------------------------------------------------

// viii) Mostrar assinaturas de uma determinada forma
// ------------------------------------------------------------
void mostrar_assinaturas_por_forma(Assinatura *, int);
// ------------------------------------------------------------

// ix) Mostrar todas as formas cadastradas
// ------------------------------------------------------------
void mostrar_formas(Forma_assinatura *);
// ------------------------------------------------------------

// x) Mostrar todos os gêneros cadastrados
// ------------------------------------------------------------
void mostrar_generos(Genero [], int);
// ------------------------------------------------------------

// Busca uma forma de assinatura pelo código para função xi
Forma_assinatura *buscar_forma(Forma_assinatura *, int);

// xi) Mostrar todos os gêneros assinados
// ------------------------------------------------------------
void mostrar_generos_assinados(Assinatura *, Forma_assinatura *);
// ------------------------------------------------------------

// xii) Mostrar todos os livros de um determinado gênero
// ------------------------------------------------------------
void mostrar_livros_por_genero(Genero [], int, int);
// ------------------------------------------------------------

// xiii) Mostrar data de vencimento da assinatura pelo CPF
// ------------------------------------------------------------
void mostrar_vencimento(Assinatura *, char []);
// ------------------------------------------------------------
#endif