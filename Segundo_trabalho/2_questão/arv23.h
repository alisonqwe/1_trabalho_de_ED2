#ifndef ARV23
#define ARV23
typedef struct infaluno InfAluno;
typedef struct infcurso InfCurso;
typedef struct infdicipina InfDisciplina;
typedef union dado Dado;
typedef struct nobase Nobase;

int contar_infos(Nobase *);
void preparar_esquerda_centro_direita(Nobase ** , Nobase ** );
int ehfolha(Nobase *);
int remover_no(Nobase ** , Nobase **, int );
int delvolver_chave_info1(Nobase *);
int delvolver_chave_info2(Nobase *) ;
Nobase *buscar_menor(Nobase *);

void jutar_nos(Nobase **no, Nobase **pai);



#endif