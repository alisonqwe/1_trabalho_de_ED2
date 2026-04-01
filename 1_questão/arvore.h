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


#endif