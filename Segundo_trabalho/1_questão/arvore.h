#ifndef ARVORE
#define ARVORE

typedef struct aluno Aluno ;
typedef struct curso Curso ;
typedef struct dicipina Disciplina ;


int inserir_no(Aluno **,  Aluno*);
int inserir_aluno(Aluno **,  Aluno*);
Aluno * ler_dados_aluno(Aluno *, Curso *);

int buscar_aluno(Aluno *, int );

void rotacionar_esq(Aluno **);

void rotacionar_dir(Aluno **);

void troca_cor(Aluno **);

int cor(Aluno *);
 






int buscar_curso(Curso *, int );



#endif
