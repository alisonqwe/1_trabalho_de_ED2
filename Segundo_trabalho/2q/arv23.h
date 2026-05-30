#ifndef ARV23
#define ARV23
#define MAX_NOME 100

typedef struct infaluno InfAluno;
typedef struct infcurso InfCurso;
typedef struct infdicipina InfDisciplina;
typedef union dado Dado;
typedef struct nobase Nobase;

/*
    (1) Imprimir matrícula e nome dos alunos
    de um determinado curso.
*/
void imprimir_matricula_nome_alunos(
    Nobase *alunos,
    int cod_curso
);


//---------------------------------------------------------------------
//questao 2

void imprimir_matricula_nome_alunos_curso_ano(Nobase *alunos,
                                              int cod_curso,
                                              int ano_ingresso);

//---------------------------------------------------------------------

//Questão 3
//----------------------------------------------------------------------
void cont_alunos(Nobase *alunos,
                 int cod_curso,
                 int *quant);
//----------------------------------------------------------------------

//Questão 4
//---------------------------------------------------------------------
void imprimir_curso_info(Dado info);

void imprimir_cursos_cresente(Nobase *cursos);
//----------------------------------------------------------------------

//Questão 5
//---------------------------------------------------------------------
Nobase *busca(Nobase *no,
              int cod);

void imprimir_curso_codigo(Nobase *cursos,
                           int cod_curso);
//----------------------------------------------------------------------

//Questão 6
//---------------------------------------------------------------------
void imprimir_curso_iguais_quant_blocos(Nobase *cursos,
                                        int quant_blocos);
//----------------------------------------------------------------------

//Questão 7
//---------------------------------------------------------------------
void imprimir_disciplinas_cresente(
    Nobase *disciplinas
);

void imprimir_disciplinas_do_curso(
    Nobase *cursos,
    int cod_curso
);

//----------------------------------------------------------------------

//Questao 8
//---------------------------------------------------------------------
void imprimir_disciplina_info(Dado info);

void imprimir_disciplina_do_curso(Nobase *cursos,
                                  int cod_curso,
                                  int cod_disciplina);
//----------------------------------------------------------------------

//Questão 9
//---------------------------------------------------------------------
void imprimir_disciplinas_bloco(Nobase *disciplinas,
                                int bloco);

void imprimir_disciplinas_bloco_curso(Nobase *cursos,
                                      int cod_curso,
                                      int num_bloco);
//----------------------------------------------------------------------

//Questão 10
//---------------------------------------------------------------------
void imprimir_disciplinas_carga_horaria(Nobase *disciplinas,
                                        int carga_horaria);

void imprimir_disciplinas_curso_carga_horaria(Nobase *cursos,
                                              int cod_curso,
                                              int carga_horaria);
//----------------------------------------------------------------------

//Questão 11
//---------------------------------------------------------------------

#endif