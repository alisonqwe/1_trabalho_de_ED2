#ifndef ARVORE
#define ARVORE


typedef struct assinatura Assinatura; 

typedef struct usuario Usuario ;

typedef struct genero Genero; 

typedef  struct forma_assinatura Forma_assinatura;

typedef struct livro Livro ; 

typedef struct data Data ; 


void ler_dados_usuario(char *, char *, char *, Data *);


int verificar_cpf(char *);
int buscar_usuario(Usuario *, char * );

Usuario *criar_usuario(char *, char *, char*, Data*);

int cadastra_assinates(Usuario **, Usuario *);


#endif