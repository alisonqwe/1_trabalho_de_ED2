#ifndef ARV23
#define ARV23
typedef struct infaluno InfAluno;
typedef struct infcurso InfCurso;
typedef struct infdicipina InfDisciplina;
typedef union dado Dado;
typedef struct nobase Nobase;

#define MAX_NOME 100

struct infaluno {
  int matricula;
  char nome[MAX_NOME];
  int cod_curso;
  int ano_ingresso;
  int semestre_ingresso;
};

struct infcurso {

  int cod_curso;
  char nome_curso[MAX_NOME];
  int quant_blocos;
  int num_semanas;

  Nobase *endereço_disciplina;
};
struct infdicipina {

  int cod_disciplinas;
  char nome_disciplina[MAX_NOME];
  int bloco;
  int carga_horaria;
};

typedef enum {
  CURSO,
  ALUNO,
  DISCIPLINA

} Tipo_dado;

union dado {
  InfCurso info_curso;
  InfAluno info_aluno;
  InfDisciplina info_disciplina;
};

struct nobase {

  Tipo_dado tipo;
  Dado info1;
  Dado info2;

  int num_infos;

  Nobase *esq;
  Nobase *cen;
  Nobase *dir;
};



#endif