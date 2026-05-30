#ifndef ARVORE
#define ARVORE

typedef struct infaluno InfAluno;
typedef struct infcurso InfCurso;
typedef struct infdicipina InfDisciplina;
typedef union dado Dado;
typedef struct nobase Nobase;

// oque falta :


// --------------------------------------------------------------------------------------
// funções base para todas as arvores
void mover_vermelho_esquerda(Nobase **);
void mover_vermelho_direita(Nobase **);
Nobase *buscar_menor(Nobase *);
void balancear(Nobase **);
void remover_menor(Nobase **);

int inserir_no(Nobase **, Nobase *);
int inserir(Nobase **, Nobase *);
void rotacionar_esq(Nobase **);

void rotacionar_dir(Nobase **);

void troca_cor(Nobase **);

int cor(Nobase *);

int delvolver_chave(Nobase *);
Nobase *busca(Nobase *, int);

int remover_no(Nobase **, int);
int remover_no_auxiliar(Nobase **, int);

// ------------------------------------------------------------------------------------
// funções de aluno

Nobase *ler_dados_aluno(Nobase *, Nobase *);
// int remover_aluno(Nobase **, int);
// void imprimir_aluno(Nobase*);

// ------------------------------------------------------------------------------------
// funções de curso

Nobase *ler_dados_curso(Nobase *);

// int remover_curso(Nobase **, int);
// void imprimir_curso(Nobase*);

// ------------------------------------------------------------------------------------
// funções de disciplina

int ler_dados_disciplinas(Nobase *);

// int remover_disciplina(Nobase **, int);
// void imprimir_disciplina(Nobase*);

// ------------------------------------------------------------------------------------
// funções de imprimir
// (1) Imprimir matricula e nome dos alunos de um determinado curso, no qual o
// usuário informe o código do curso;

void imprimir_matricula_nome_alunos(Nobase *, int);

// ------------------------------------------------------------------------------------

// (2) Imprimir matricula e nome dos alunos de um determinado curso que entraram
// em um determinado ano, no qual o usuário informe o código do curso e o ano de
// ingresso;
void imprimir_matricula_nome_alunos_curso_ano(Nobase *, int, int);

// ------------------------------------------------------------------------------------
// (3) Mostrar quantos alunos tem um determinado curso.
void cont_alunos(Nobase *, int, int *);
void quante_alunos_curso(Nobase *, int);

// ------------------------------------------------------------------------------------
// (4) Imprimir a árvore de cursos em ordem crescente pelo código do curso;
void imprimir_cursos_cresente(Nobase *);
void imprimir_curso(Nobase *);

// ------------------------------------------------------------------------------------
// (5) Imprimir os dados de um curso dado o código do mesmo;
void imprimir_curso_codigo(Nobase *, int);

// ------------------------------------------------------------------------------------
// (6) Imprimir todos os cursos com a mesma quantidade de blocos, onde o usuário
// informe a quantidade de blocos;

void imprimir_curso_iguais_quant_blocos(Nobase *, int);

// ----------------------------------------------------------------------------------
// (7) Imprimir a árvore de disciplinas em ordem
// crescente pelo código das disciplinas dado o código do curso;
void imprimir_disciplinas_do_curso(Nobase *, int);
void imprimir_disciplinas_cresente(Nobase *);

// ----------------------------------------------------------------------------------
//(8) Imprimir os dados de uma disciplina dado o código dela e do curso ao qual
//ela pertence;

void imprimir_disciplina_do_curso(Nobase *, int, int);
void imprimir_disciplina(Nobase *);

// ----------------------------------------------------------------------------------
// (9) Imprimir as disciplinas de um determinado bloco de um curso, dado o bloco
// e o código do curso;

void imprimir_disciplinas_bloco(Nobase *, int);
void imprimir_disciplinas_bloco_curso(Nobase *, int, int);

// ----------------------------------------------------------------------------------
//(10)Imprimir todas as disciplinas de um determinado
// curso com a mesma carga horária, onde o código do curso e a carga horária
// devem ser informadas pelo usuário;
void imprimir_disciplinas_carga_horaria(Nobase *, int);
void imprimir_disciplinas_curso_carga_horaria(Nobase *, int, int);

// ----------------------------------------------------------------------------------
//(11)Excluir uma disciplina dado o código
// da disciplina e o código do curso;
int remover_disciplina_curso(Nobase **, int, int);


// ----------------------------------------------------------------------------------
//(12)Excluir um curso dado o código do
// mesmo, desde que não tenha nenhuma disciplina cadastrada para aquele curso.
int remover_curso_sem_disciplinas(Nobase **, int);

#endif
