#include "arvore.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <threads.h>
#include <time.h>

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
  Vermelho,
  Preto

} Cor;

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
  Dado dado;

  Cor cor;

  Nobase *esq;
  Nobase *dir;
};

// struct aluno {

//   InfAluno info;
//   Aluno *esq;
//   Aluno *dir;
//   int cor;
//   //   0 =preto
//   //   1 = vermelho
// };
// struct curso {

//   INfCurso info;
//   Curso *esq;
//   Curso *dir;
//   int cor;
//   //   0 =preto
//   //   1 = vermelho
// };

// struct dicipina {

//   INfDisciplina info;
//   Disciplina *esq;
//   Disciplina *dir;
//   int cor;
//   //   0 =preto
//   //   1 = vermelho
// };

// --------------------------------------------------------------------------------------
// funções base para todas as arvores
void rotacionar_esq(Nobase **r) {
  Nobase *auxi = (*r)->dir;
  (*r)->dir = auxi->esq;
  auxi->esq = (*r);
  auxi->cor = (*r)->cor;
  (*r)->cor = Vermelho;
  (*r) = auxi;
}

void rotacionar_dir(Nobase **r) {
  Nobase *auxi = (*r)->esq;
  (*r)->esq = auxi->dir;
  auxi->dir = (*r);
  auxi->cor = (*r)->cor;
  (*r)->cor = Vermelho;
  (*r) = auxi;
}

void troca_cor(Nobase **r) {
  if (*r != NULL) {
    if ((*r)->cor == Vermelho) {
      (*r)->cor = Preto;
    } else {
      (*r)->cor = Vermelho;
    }

    if ((*r)->esq != NULL) {
      if ((*r)->esq->cor == Vermelho) {
        (*r)->esq->cor = Preto;
      } else {
        (*r)->esq->cor = Vermelho;
      }
    }

    if ((*r)->dir != NULL) {
      if ((*r)->dir->cor == Vermelho) {
        (*r)->dir->cor = Preto;

      } else {
        (*r)->dir->cor = Vermelho;
      }
    }
  }
}

int cor(Nobase *r) {
  int cor;
  if (r == NULL) {
    cor = Preto;

  } else {
    cor = r->cor;
  }
  return cor;
}

// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// todas as funções auxiliares de aluno

int buscar_aluno(Nobase *aluno, int mat) {
  int achou;

  if (aluno != NULL) {
    if (aluno->dado.info_aluno.matricula == mat) {

      achou = 1;

    } else if (mat < aluno->dado.info_aluno.matricula) {

      achou = buscar_aluno(aluno->esq, mat);
    } else {
      achou = buscar_aluno(aluno->dir, mat);
    }
  } else {
    achou = 0;
  }
  return achou;
}
Nobase *ler_dados_aluno(Nobase *aluno, Nobase *curso) {

  Nobase *novo = NULL;

  if (curso == NULL) {

    printf("Impossivel cadastra aluno, pois não tem curso ainda \n");

  } else {

    novo = (Nobase *)malloc(sizeof(Nobase));
    if (novo != NULL) {
      int mat;

      printf("Digite a matricula do aluno :");
      scanf("%d", &mat);
      while (buscar_aluno(aluno, mat)) {
        printf("a matricula do aluno ja existe, tente novamente :");
        scanf("%d", &mat);
      }
      char nome[MAX_NOME];
      printf("Digite o nome do aluno :");
      scanf(" %99[^\n]", nome);
      getchar(); // limpa o buffer

      int cod;

      printf("Digite o codigo do seu curso:");
      scanf("%d", &cod);

      while (!(buscar_curso(curso, cod))) {
        printf("Curso não encontrado, Digite o codigo do seu curso novamente:");
        scanf("%d", &cod);
      }

      int ano;
      printf("Digite o ano ingresante: ");
      scanf("%d", &ano);

      int semestre;
      printf("Digite o semestre ingresante: ");
      scanf("%d", &semestre);

      novo->dado.info_aluno.matricula = mat;
      strcpy(novo->dado.info_aluno.nome, nome);
      novo->dado.info_aluno.cod_curso = cod;
      novo->dado.info_aluno.ano_ingresso = ano;
      novo->dado.info_aluno.semestre_ingresso = semestre;
      novo->cor = Vermelho;
      novo->tipo = ALUNO;
      novo->esq = NULL;
      novo->dir = NULL;
    }
  }

  return novo;
}
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// função de inserir para todas as arvores, de acordo com o se tipo
int inserir_no(Nobase **r, Nobase *novo) {
  int sucesso;

  if ((*r) == NULL) {

    (*r) = novo;
    sucesso = 1;
  } else {
    if (novo->tipo == ALUNO) {
      if (novo->dado.info_aluno.matricula < (*r)->dado.info_aluno.matricula) {

        sucesso = inserir_no(&((*r)->esq), novo);
      } else {
        sucesso = inserir_no(&((*r)->dir), novo);
      }

    } else if (novo->tipo == CURSO) {
      if (novo->dado.info_curso.cod_curso < (*r)->dado.info_curso.cod_curso) {

        sucesso = inserir_no(&((*r)->esq), novo);
      } else {
        sucesso = inserir_no(&((*r)->dir), novo);
      }

    } else {
      if (novo->dado.info_disciplina.cod_disciplinas <
          (*r)->dado.info_disciplina.cod_disciplinas) {

        sucesso = inserir_no(&((*r)->esq), novo);
      } else {
        sucesso = inserir_no(&((*r)->dir), novo);
      }
    }
  }

  if (cor((*r)->esq) == Preto && cor((*r)->dir) == Vermelho) {

    rotacionar_esq(r);
  }
  if (cor((*r)->esq) == Vermelho && cor((*r)->esq->esq) == Vermelho) {
    rotacionar_dir(r);
  }
  if (cor((*r)->esq) == Vermelho && cor((*r)->dir) == Vermelho) {
    troca_cor(r);
  }
  return sucesso;
}

int inserir(Nobase **r, Nobase *novo) {

  int sucesso = 0;
  if (novo != NULL) {
    sucesso = inserir_no(r, novo);
    if ((*r) != NULL) {
      (*r)->cor = Preto;
    }
  }

  return sucesso;
}

// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// todas as funções auxiliares de curso

Nobase *ler_dados_curso(Nobase *cursos) {

  Nobase *novo;
  novo = NULL;
  if (novo != NULL) {
    int cod;
    printf("Digite o codigo do curso :");
    scanf("%d", &cod);
    while (buscar_curso(cursos, cod)) {
      printf(" o codigo do curso ja exite, tente novamente :");
      scanf("%d", &cod);
    }
    char nome[MAX_NOME];
    printf("Digite o nome do curso :");
    scanf(" %99[^\n]", nome);
    getchar(); // limpa o buffer

    int quant;
    printf("Digite a quantidade de blocos: ");
    scanf("%d", &quant);

    int semanas;
    printf("Digite a quantidade de semanas: ");
    scanf("%d", &semanas);

    while (semanas != 15 || semanas != 18 || semanas != 20) {
      printf("Digite a quantidade de semanas inavalida, tente (exemplo: 15, "
             "18, 20. Na UFPI é 15) : ");
      scanf("%d", &semanas);
    }

    novo->dado.info_curso.cod_curso = cod;
    strcpy(novo->dado.info_curso.nome_curso, nome);
    novo->dado.info_curso.num_semanas = semanas;
    novo->dado.info_curso.quant_blocos = quant;
    novo->cor = Vermelho;
    novo->tipo = CURSO;
    novo->dado.info_curso.endereço_disciplina = NULL;
    novo->esq = NULL;
    novo->dir = NULL;
  }
  return novo;
}

int buscar_curso(Nobase *curso, int cod) {
  int achou;

  if (curso != NULL) {
    if (curso->dado.info_curso.cod_curso == cod) {

      achou = 1;

    } else if (cod < curso->dado.info_curso.cod_curso) {

      achou = buscar_curso(curso->esq, cod);
    } else {
      achou = buscar_curso(curso->dir, cod);
    }
  } else {
    achou = 0;
  }
  return achou;
}

// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// todas as funções auxiliares de disciplinas

int ler_dados_disciplinas(Nobase *disciplinas, Nobase **curso) {
  int sucesso;

  if ((*curso) != NULL) {

    int cod_curso;
    printf("Digite o codigo do curso dessa disciplina : ");
    scanf("%d", &cod_curso);
    while (!buscar_curso((*curso), cod_curso)) {
      printf("codigo invalido, digite o codigo de um curso valido : ");
      scanf("%d", &cod_curso);
    }
    Nobase *novo;
    novo = NULL;
    if (novo != NULL) {
      int cod;
      printf("Digite o codigo da disciplina :");
      scanf("%d", &cod);
      while (buscar_disciplina(disciplinas, cod)) {
        printf(" o codigo da disciplina ja existe, tente novamente :");
        scanf("%d", &cod);
      }
      char nome[MAX_NOME];
      printf("Digite o nome da disciplina :");
      scanf(" %99[^\n]", nome);
      getchar(); // limpa o buffer

      int bloco;
      printf("Digite o bloco da disciplina: menor que %d ",(*curso)->dado.info_curso.quant_blocos);
      scanf("%d", &bloco);
      while (bloco > (*curso)->dado.info_curso.quant_blocos) {
        printf(" numero do bloco invalido, tente novamente:");
        scanf("%d", &bloco);
      }

      int carga;
      printf("Digite a carga horaria: ");
      scanf("%d", &carga);
      while ( carga % (*curso)->dado.info_curso.num_semanas != 0) {
         printf("carga horaria invalida, Digite a carga horaria que seja um numero múltipla do número de semanas do curso que é %d : ", (*curso)->dado.info_curso.num_semanas);
         scanf("%d", &carga);

      
      }



      novo->dado.info_disciplina.cod_disciplinas = cod;
      strcpy(novo->dado.info_disciplina.nome_disciplina, nome);
      novo->dado.info_disciplina.bloco= bloco;
      novo->dado.info_disciplina.carga_horaria = carga;
      novo->cor = Vermelho;
      novo->tipo = DISCIPLINA;
      novo->esq = NULL;
      novo->dir = NULL;

      sucesso = inserir(curso, novo);
    }
  } else {
    sucesso = 0;
  }
  return sucesso;
}
int buscar_disciplina(Nobase *disciplinas, int cod){
    int achou;

  if (disciplinas != NULL) {
    if (disciplinas->dado.info_disciplina.cod_disciplinas == cod) {

      achou = 1;

    } else if (cod < disciplinas->dado.info_disciplina.cod_disciplinas) {

      achou = buscar_curso(disciplinas->esq, cod);
    } else {
      achou = buscar_curso(disciplinas->dir, cod);
    }
  } else {
    achou = 0;
  }
  return achou;
}
