#ifndef ARVORE
#define ARVORE

typedef struct infaluno InfAluno;
typedef struct infcurso InfCurso;
typedef struct infdicipina InfDisciplina;
typedef union dado Dado;
typedef struct nobase Nobase;



// --------------------------------------------------------------------------------------
// funções base para todas as arvores 

int inserir_no(Nobase **, Nobase *);
int inserir(Nobase **, Nobase *);
void rotacionar_esq(Nobase **);

void rotacionar_dir(Nobase **);

void troca_cor(Nobase **);

int cor(Nobase *);

// ------------------------------------------------------------------------------------
// funções de aluno 

Nobase *ler_dados_aluno(Nobase *, Nobase *);
int buscar_aluno(Nobase *, int);
// int remover_aluno(Nobase **, int);
// void imprimir_aluno(Nobase*);


// ------------------------------------------------------------------------------------
// funções de curso 

Nobase *ler_dados_curso(Nobase *);
int buscar_curso(Nobase *, int);
// int remover_curso(Nobase **, int);
// void imprimir_curso(Nobase*);


// ------------------------------------------------------------------------------------
// funções de disciplina

 int ler_dados_disciplinas(Nobase *, Nobase **);
int buscar_disciplina(Nobase *, int);
// int remover_disciplina(Nobase **, int);
// void imprimir_disciplina(Nobase*);


#endif
