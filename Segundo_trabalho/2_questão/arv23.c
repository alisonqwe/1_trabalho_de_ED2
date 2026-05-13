#include "arv23.h"

// #include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

// nó com 1 info
// nó com 2 infos
// remover de folha
// remover de nó interno
// emprestar do irmão esquerdo
// emprestar do irmão direito
// fundir nós
// raiz ficar vazia

void jutar_nos_centro_direita(Nobase **pai) {

  (*pai)->cen->esq->info1 = (*pai)->cen->info1;
  (*pai)->cen->info1 = (*pai)->cen->cen->info1;
  (*pai)->cen->cen->info1 = (*pai)->info2;
  (*pai)->cen->info2 = (*pai)->dir->info1;
  (*pai)->cen->cen->info2 = (*pai)->dir->esq->info1;
  (*pai)->cen->dir = (*pai)->dir->cen;
  (*pai)->cen->num_infos = 2;
  (*pai)->cen->cen->num_infos = 2;
  (*pai)->num_infos = 1;
  free((*pai)->dir);
}
void jutar_nos_esquerda_centro(Nobase **no, Nobase **pai) {

  (*no)->esq->info1 = (*no)->info1;
  (*no)->info1 = (*no)->cen->info1;
  (*no)->cen->info1 = (*pai)->info1;
  (*no)->info2 = (*pai)->cen->info1;
  (*no)->cen->info2 = (*pai)->cen->esq->info1;
  (*no)->dir = (*pai)->cen->cen;
  (*no)->num_infos = 2;
  (*no)->cen->num_infos = 2;
  (*pai)->num_infos = 0;
  free((*pai));
  *pai = NULL;
}
void preparar_esquerda_centro_direita(Nobase **no, Nobase **pai) {

  if ((*pai)->num_infos == 2) {

    (*no)->info1 = (*no)->cen->info1;
    (*no)->cen->info1 = (*pai)->info1;
    Nobase *menor = buscar_menor((*pai)->cen);
    (*pai)->info1 = menor->info1;

    if (contar_infos((*pai)->cen) > 3) {

      remover_no(&(*pai)->cen, pai, delvolver_chave_info1(menor));

    } else {

      if (contar_infos((*pai)->dir) > 3) {

        (*pai)->cen->esq->info1 = (*pai)->cen->info1;
        (*pai)->cen->info1 = (*pai)->cen->cen->info1;
        (*pai)->cen->cen->info1 = (*pai)->info2;
        Nobase *menor_dir = buscar_menor((*pai)->dir);
        (*pai)->info2 = menor_dir->info1;
        remover_no(&(*pai)->dir, pai, delvolver_chave_info1(menor_dir));

      } else {

        jutar_nos_centro_direita(pai);
      }
    }
  } else {

    jutar_nos_esquerda_centro(no, pai);
  }
}

Nobase *buscar_menor(Nobase *no) {

  Nobase *menor = no;

  if (menor != NULL) {
    while (menor->esq != NULL) {

      menor = menor->esq;
    }
  }
  return menor;
}

int ehfolha(Nobase *no) {
  int folha = 0;

  if (no != NULL) {

    if (no->esq == NULL) {
      folha = 1;
    }
  }

  return folha;
}

int remover_folha_info1(Nobase **no, Nobase **pai) {
  int sucesso = 0;

  if ((*no)->num_infos == 2) {

    (*no)->info1 = (*no)->info2;
    (*no)->num_infos = 1;
    sucesso = 1;

  } else {
    // verifica se o pai dele é null
    if (*pai != NULL) {

      if ((*pai)->cen->num_infos == 1) {

        if ((*pai)->num_infos == 1) {

          (*pai)->info2 = (*pai)->cen->info1;
          free((*no));
          free(((*pai)->cen));
          (*pai)->esq = NULL;
          (*pai)->cen = NULL;

        } else {
          if ((*pai)->dir->num_infos == 1) {

            (*no)->info1 = (*pai)->info1;
            (*pai)->info1 = (*pai)->cen->info1;
            (*pai)->cen->info1 = (*pai)->info2;
            (*pai)->cen->info2 = (*pai)->dir->info1;
            free((*pai)->dir);
            (*pai)->dir = NULL;
            (*pai)->num_infos = 1;
            sucesso = 1;
          } else {
            (*no)->info1 = (*pai)->info1;
            (*pai)->info1 = (*pai)->cen->info1;
            (*pai)->cen->info1 = (*pai)->info2;
            (*pai)->info2 = (*pai)->dir->info1;
            (*pai)->dir->info1 = (*pai)->dir->info2;
            (*pai)->dir->num_infos = 1;
          }
        }

      } else {
        (*no)->info1 = (*pai)->info1;
        (*pai)->info1 = (*pai)->cen->info1;
        (*pai)->cen->info1 = (*pai)->cen->info2;
        (*pai)->cen->num_infos = 1;
        sucesso = 1;
      }
    } else {

      free(*no);
      *no = NULL;
    }
  }
  return sucesso;
}

int delvolver_chave_info1(Nobase *no) {
  int chave;
  if (no->tipo == ALUNO) {
    chave = no->info1.info_aluno.matricula;

  } else if (no->tipo == CURSO) {
    chave = no->info1.info_curso.cod_curso;
  } else {
    chave = no->info1.info_disciplina.cod_disciplinas;
  }

  return chave;
}
int delvolver_chave_info2(Nobase *no) {
  int chave;
  if (no->tipo == ALUNO) {
    chave = no->info2.info_aluno.matricula;

  } else if (no->tipo == CURSO) {
    chave = no->info2.info_curso.cod_curso;
  } else {
    chave = no->info2.info_disciplina.cod_disciplinas;
  }

  return chave;
}

int contar_infos(Nobase *no) {
  int quant = 0;

  if (no != NULL) {

    quant += contar_infos(no->esq);

    if (no->num_infos >= 1) {

      quant += contar_infos(no->cen);
    }

    if (no->num_infos == 2) {

      quant += contar_infos(no->dir);
    }
  }

  return quant;
}
// ------------------------------------------------------------------------------------

int remover_no_info1(Nobase **no) {
  int sucesso = 0;

  Nobase *maior = buscar_menor((*no)->dir);

  if (maior != NULL) {

    int chave_substituta;

    if (maior->num_infos == 2) {
      (*no)->info1 = maior->info2;
      chave_substituta = delvolver_chave_info2(maior);
    } else {
      (*no)->info1 = maior->info1;
      chave_substituta = delvolver_chave_info1(maior);
    }

    // remove o elemento antigo lá da subárvore direita

    sucesso = remover_no(&((*no)->dir), no, chave_substituta);
  }

  return sucesso;
}
int remover_no(Nobase **no, Nobase **pai, int chave) {
  int sucesso = 0;

  if (*no != NULL) {
    // verifica o caso em que o no tem duas infos
    if ((*no)->num_infos == 2) {
      // verifica se ele é folha
      if (ehfolha(*no)) {

        if (delvolver_chave_info2((*no)) == chave) {

          (*no)->num_infos = 1;

        } else if (delvolver_chave_info1((*no)) == chave) {

          sucesso = remover_folha_info1(no, pai);
        }

        // verificando agora um caso em que ele não é folha e o pai não é null
        // ou seja, ele esta no meio de dois nos
      } else if (!ehfolha((*no))) {

        if (chave == delvolver_chave_info1((*no))) {

          // antes de remover um intem, verifica se o no tem mais de 3
          // elemento
          if (contar_infos((*no)) < 3) {

            preparar_esquerda_centro_direita(no, pai);
          } else {
            sucesso = remover_no_info1(no);
          }
        } else if (chave == delvolver_chave_info2((*no))) {
        }

      } else {
      }
    }
  }

  return sucesso;
}
