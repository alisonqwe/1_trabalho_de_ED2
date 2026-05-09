#ifndef ARVORE
#define ARVORE



typedef struct infaluno InfAluno ;
typedef struct infcurso InfCurso ;
typedef struct infdicipina InfDisciplina ;
typedef union dado Dado ;
typedef struct nobase Nobase;




int inserir_no(Nobase **,  Nobase* );
int inserir(Nobase **,  Nobase*);
Nobase * ler_dados_aluno(Nobase *, Nobase *);

int buscar_aluno(Nobase *, int );

void rotacionar_esq(Nobase **);

void rotacionar_dir(Nobase **);

void troca_cor(Nobase **);

int cor(Nobase *);
 






int buscar_curso(Nobase *, int );



#endif
