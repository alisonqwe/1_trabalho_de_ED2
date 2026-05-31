#ifndef ARV23
#define ARV23
#define MAX_NOME 100

#define MAX_NOME 100

typedef struct infaluno InfAluno;
typedef struct infcurso InfCurso;
typedef struct infdicipina InfDisciplina;
typedef union dado Dado;
typedef struct nobase Nobase;

/* ── Tipo do dado guardado no nó ── */
typedef enum {
    CURSO,
    ALUNO,
    DISCIPLINA
} Tipo_dado;
 
/* ── Structs de conteúdo ── */
struct infaluno {
    int  matricula;
    char nome[MAX_NOME];
    int  cod_curso;
    int  ano_ingresso;
    int  semestre_ingresso;
};
 
struct infcurso {
    int    cod_curso;
    char   nome_curso[MAX_NOME];
    int    quant_blocos;
    int    num_semanas;
    Nobase *endereço_disciplina;
};
 
struct infdicipina {
    int  cod_disciplinas;
    char nome_disciplina[MAX_NOME];
    int  bloco;
    int  carga_horaria;
};
 
union dado {
    InfCurso      info_curso;
    InfAluno      info_aluno;
    InfDisciplina info_disciplina;
};
 
/* ── Nó da árvore 2-3 (definição completa aqui para todos os .c) ── */
struct nobase {
    Tipo_dado tipo;
    Dado      info1;
    Dado      info2;
    int       num_infos;
    Nobase   *esq;
    Nobase   *cen;
    Nobase   *dir;
};

/* ── Funções base ── */
int        buscar_chave(Dado info);        /* usa no->tipo internamente via wrapper */
int        buscar_chave_tipo(Dado info, Tipo_dado tipo);
 
int        ehfolha(Nobase *no);
Nobase    *buscar_menor_elemento(Nobase *no);
Dado      *buscar_conteudo(Nobase *subArvore, int chave);
 
/* ── Inserção ── */
Nobase *criar_no(Dado info, Nobase *filho_esquerdo, Nobase *filho_centro);
void    adicionar_infor(Nobase **atual, Dado info, Nobase *filho);
Nobase *quebra_no(Nobase **no, Dado info, Dado *sobe, Nobase *filho);
Nobase *inserir_no(Nobase *pai, Nobase **subArvore, Dado info, Dado *sobe, int *resp);
 
/* ── Remoção ── */
int remover_no(Nobase **raiz, int chave);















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


/*
 * Remove uma chave da árvore 2-3.
 * Retorna 1 em caso de sucesso e 0 caso contrário.
 */
int remover_no(
    Nobase **raiz,
    int chave
);
#endif