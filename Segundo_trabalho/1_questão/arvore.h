#ifndef ARVORE
#define ARVORE

typedef struct infaluno InfAluno ;
typedef struct infcurso INfCurso ;
typedef struct infdicipina INfDisciplina ;
typedef union dado Dado ;

typedef struct aluno Aluno ;
typedef struct curso Curso ;
typedef struct dicipina Disciplina ;


int inserir_no(Aluno **,  Aluno*);
int inserir_aluno(Aluno **,  Aluno*);
Aluno * ler_dados_aluno(Aluno *, Curso *);

int buscar_aluno(Aluno *, int );

void rotacionar_esq_aluno(Aluno **);

void rotacionar_dir_aluno(Aluno **);

void troca_cor_aluno(Aluno **);

int cor_aluno(Aluno *);
 






int buscar_curso(Curso *, int );



#endif
