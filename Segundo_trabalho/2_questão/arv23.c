#include "arv23.h"

// #include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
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

int juntar_raiz_esquerda_centro(Nobase **no) {
  int sucesso = 0;

  Nobase *esq = (*no)->esq;
  Nobase *cen = (*no)->cen;

  if (esq != NULL && cen != NULL) {

    if ((*no)->esq != NULL && (*no)->cen != NULL) {
      (*no)->info1 = (*no)->esq->info1;
      (*no)->info2 = (*no)->cen->info1;
      (*no)->num_infos = 2;
      (*no)->esq = NULL;
      (*no)->cen = NULL;
      (*no)->dir = NULL;

      free(esq);
      free(cen);
      sucesso = 1;
    }
  }

  return sucesso;
}

void emprestar_folha_cen_para_esq(Nobase **pai) {
  Nobase *esq = (*pai)->esq;
  Nobase *cen = (*pai)->cen;

  esq->info1 = (*pai)->info1;
  esq->num_infos = 1;

  (*pai)->info1 = cen->info1;

  cen->info1 = cen->info2;
  cen->num_infos = 1;
}
void emprestar_folha_esq_para_cen(Nobase **pai) {
  Nobase *esq = (*pai)->esq;
  Nobase *cen = (*pai)->cen;

  cen->info1 = (*pai)->info1;
  cen->num_infos = 1;

  (*pai)->info1 = esq->info2;

  esq->num_infos = 1;
}
void emprestar_folha_dir_para_cen(Nobase **pai) {

  Nobase *cen = (*pai)->cen;
  Nobase *dir = (*pai)->dir;

  cen->info1 = (*pai)->info2;
  cen->num_infos = 1;

  (*pai)->info2 = dir->info1;

  dir->info1 = dir->info2;
  dir->num_infos = 1;
}
void emprestar_folha_cen_para_dir(Nobase **pai) {

  Nobase *cen = (*pai)->cen;
  Nobase *dir = (*pai)->dir;

  dir->info1 = (*pai)->info2;
  dir->num_infos = 1;

  (*pai)->info2 = cen->info2;

  cen->num_infos = 1;
}

int posicao_filho(Nobase *pai, Nobase *filho) {
  int pos = -1;

  if (pai != NULL && filho != NULL) {
    if (pai->esq == filho) {
      pos = 0;
    } else if (pai->cen == filho) {
      pos = 1;
    } else if (pai->dir == filho) {
      pos = 2;
    }
  }

  return pos;
}
// certo
// quando o valor que quero remover estar no info 1 e na esquerda e o pai não é
// null
void juntar_folhas_esquerda_centro(Nobase **pai) {

  Nobase *esq = (*pai)->esq;
  Nobase *cen = (*pai)->cen;

  esq->info1 = (*pai)->info1;
  esq->info2 = cen->info1;
  esq->num_infos = 2;

  free(cen);

  (*pai)->cen = NULL;

  if ((*pai)->num_infos == 2) {
    (*pai)->info1 = (*pai)->info2;
    (*pai)->cen = (*pai)->dir;
    (*pai)->dir = NULL;
    (*pai)->num_infos = 1;
  } else {
    (*pai)->num_infos = 0;
  }
}
// certo
void juntar_nos_folhas_centro_direita(Nobase **pai) {
  Nobase *cen = (*pai)->cen;
  Nobase *dir = (*pai)->dir;

  cen->info2 = (*pai)->info2;

  cen->num_infos = 2;

  free(dir);
  (*pai)->dir = NULL;

  (*pai)->num_infos = 1;
}
// certo
void juntar_nos_internos_centro_direita(Nobase **pai) {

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
  (*pai)->dir = NULL;
}
// certo
void juntar_nos_internos_esquerda_centro(Nobase **no, Nobase **pai) {

  (*no)->esq->info1 = (*no)->info1;
  (*no)->info1 = (*no)->cen->info1;
  (*no)->cen->info1 = (*pai)->info1;
  (*no)->info2 = (*pai)->cen->info1;
  (*no)->cen->info2 = (*pai)->cen->esq->info1;
  (*no)->dir = (*pai)->cen->cen;
  (*no)->num_infos = 2;
  (*no)->cen->num_infos = 2;
  (*pai)->num_infos = 0;
}
// função que vai pegar emprestado do no irmão do lado direito quando
// nescessario, ou então juntar esses nos, quando o tamanho de ambos é <3
int preparar_esquerda_centro_direita_info1(Nobase **no, Nobase **pai) {
  int sucesso = 0;

  if (pai != NULL && *pai != NULL) {

    if ((*pai)->num_infos == 2) {

      (*no)->info1 = (*no)->cen->info1;
      (*no)->cen->info1 = (*pai)->info1;
      Nobase *menor = buscar_menor((*pai)->cen);
      (*pai)->info1 = menor->info1;

      if (contar_infos((*pai)->cen) > 3) {

        sucesso = remover_no(&(*pai)->cen, pai, devolver_chave_info1(menor));

      } else {

        if (contar_infos((*pai)->dir) > 3) {

          if (!ehfolha((*pai)->cen)) {
            (*pai)->cen->esq->info1 = (*pai)->cen->info1;
            (*pai)->cen->info1 = (*pai)->cen->cen->info1;
            (*pai)->cen->cen->info1 = (*pai)->info2;
            Nobase *menor_dir = buscar_menor((*pai)->dir);
            (*pai)->info2 = menor_dir->info1;
            sucesso =
                remover_no(&(*pai)->dir, pai, devolver_chave_info1(menor_dir));
          } else {
            if ((*pai)->dir != NULL && (*pai)->dir->num_infos == 2) {
              emprestar_folha_dir_para_cen(pai);
              sucesso = 1;
            } else {
              juntar_nos_folhas_centro_direita(pai);
              sucesso = 1;
            }
          }
        } else {

          if (ehfolha((*pai)->cen)) {
            juntar_nos_folhas_centro_direita(pai);
            sucesso = 1;
          } else {
            juntar_nos_internos_centro_direita(pai);
            sucesso = 1;
          }
        }
      }
    } else {

      if (ehfolha(*no)) {
        juntar_folhas_esquerda_centro(pai);

      } else {
        juntar_nos_internos_esquerda_centro(no, pai);
      }
      sucesso = 1;
    }
  }

  return sucesso;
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
Nobase *buscar_maior(Nobase *no) {
  Nobase *maior = no;

  if (maior != NULL) {
    while (!ehfolha(maior)) {
      if (maior->num_infos == 2 && maior->dir != NULL) {
        maior = maior->dir;
      } else {
        maior = maior->cen;
      }
    }
  }

  return maior;
}

int ehfolha(Nobase *no) {
  int folha = 0;

  if (no != NULL) {

    if (no->esq == NULL && no->cen == NULL && no->dir == NULL) {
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
    if (pai != NULL && *pai != NULL) {

      if (posicao_filho(*pai, *no) == 0) {

        if ((*pai)->cen->num_infos == 1) {

          if ((*pai)->num_infos == 1) {

            (*pai)->info2 = (*pai)->cen->info1;
            (*pai)->num_infos = 2;
            free((*pai)->esq);
            free((*pai)->cen);
            (*pai)->esq = NULL;
            (*pai)->cen = NULL;
            (*pai)->dir = NULL;
            sucesso = 1;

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
              sucesso = 1;
            }
          }

        } else {
          (*no)->info1 = (*pai)->info1;
          (*pai)->info1 = (*pai)->cen->info1;
          (*pai)->cen->info1 = (*pai)->cen->info2;
          (*pai)->cen->num_infos = 1;
          sucesso = 1;
        }
      } else if (posicao_filho(*pai, *no) == 1) {

        if ((*pai)->esq->num_infos == 2) {
          emprestar_folha_esq_para_cen(pai);
          sucesso = 1;
        } else if ((*pai)->num_infos == 2 && (*pai)->dir->num_infos == 2) {
          emprestar_folha_dir_para_cen(pai);
          sucesso = 1;
        } else {
          juntar_folhas_esquerda_centro(pai);
          sucesso = 1;
        }

      } else if ((*pai)->num_infos == 2 && posicao_filho(*pai, *no) == 2) {

        if ((*pai)->cen->num_infos == 2) {
          emprestar_folha_cen_para_dir(pai);
          sucesso = 1;
        } else {
          juntar_nos_folhas_centro_direita(pai);
          sucesso = 1;
        }
      }

    } else {

      free(*no);
      *no = NULL;
      sucesso = 1;
    }
  }
  return sucesso;
}

int devolver_chave_info1(Nobase *no) {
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
int devolver_chave_info2(Nobase *no) {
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
    quant += no->num_infos;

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

int remover_no_info1(Nobase **no, Nobase **pai) {
  int sucesso = 0;

  if (ehfolha(*no)) {

    sucesso = remover_folha_info1(no, pai);

  } else {

    // Caso 1:
    // Se a subárvore do centro tem informações suficientes,
    // troca o info1 pelo menor do centro.

    if (contar_infos((*no)->cen) > 3) {

      Nobase *menor = buscar_menor((*no)->cen);

      if (menor != NULL) {
        (*no)->info1 = menor->info1;

        sucesso = remover_no(&((*no)->cen), no, devolver_chave_info1(menor));
      }

    } else {

      // Caso 2:
      // Se o nó é raiz, ou seja, não tem pai.

      if (pai == NULL || *pai == NULL) {

        // Caso 2.1:
        // Se os filhos da raiz são folhas, junta as duas folhas
        // dentro da própria raiz.

        if (ehfolha((*no)->esq) && ehfolha((*no)->cen)) {

          (*no)->info1 = (*no)->esq->info1;
          (*no)->info2 = (*no)->cen->info1;
          (*no)->num_infos = 2;

          free((*no)->esq);
          free((*no)->cen);

          (*no)->esq = NULL;
          (*no)->cen = NULL;
          (*no)->dir = NULL;

          sucesso = 1;

        } else {

          // Caso 2.2:
          // A raiz é interna e seus filhos também são internos.

          // Aqui, como o centro não tem informações suficientes,
          // tentamos pegar o maior da esquerda.

          if (contar_infos((*no)->esq) >3) {

            Nobase *maior = buscar_maior((*no)->esq);

            if (maior != NULL) {

              if (maior->num_infos == 2) {
                (*no)->info1 = maior->info2;
                sucesso =
                    remover_no(&((*no)->esq), no, devolver_chave_info2(maior));
              } else {
                (*no)->info1 = maior->info1;
                sucesso =
                    remover_no(&((*no)->esq), no, devolver_chave_info1(maior));
              }
            }

          } else {

            // 2.3
            //  centro fraco e esquerda fraca.

            // Nesse caso, diminuir a altura da árvore.

            sucesso = juntar_raiz_esquerda_centro(no);
          }
        }

      } else {

        // Caso 3:
        // O nó não é raiz, então usa sua função de preparação
        // com o pai.

        sucesso = preparar_esquerda_centro_direita_info1(no, pai);
      }
    }
  }

  return sucesso;
}
int remover_no_info2(Nobase **no) {
  int sucesso = 0;

  if (ehfolha(*no)) {

    (*no)->num_infos = 1;
    sucesso = 1;

  } else if (ehfolha((*no)->dir)) {
    if ((*no)->dir->num_infos == 2) {

      (*no)->info2 = (*no)->dir->info1;
      (*no)->dir->info1 = (*no)->dir->info2;
      (*no)->dir->num_infos = 1;
      sucesso = 1;

    } else if ((*no)->cen->num_infos == 2) {

      (*no)->info2 = (*no)->cen->info2;
      (*no)->cen->num_infos = 1;
      sucesso = 1;

    } else {

      (*no)->cen->info2 = (*no)->dir->info1;
      (*no)->cen->num_infos = 2;
      (*no)->num_infos = 1;
      free((*no)->dir);
      (*no)->dir = NULL;
      sucesso = 1;
    }

  } else {

    if (contar_infos((*no)->dir) > 3) {

      Nobase *menor = buscar_menor((*no)->dir);
      (*no)->info2 = menor->info1;
      sucesso = remover_no(&(*no)->dir, no, devolver_chave_info1(menor));

    } else if (contar_infos((*no)->cen) > 3) {

      Nobase *maior = buscar_maior((*no)->cen);

      if (maior->num_infos == 2) {
        (*no)->info2 = maior->info2;
        sucesso = remover_no(&(*no)->cen, no, devolver_chave_info2(maior));

      } else {
        (*no)->info2 = maior->info1;
        sucesso = remover_no(&(*no)->cen, no, devolver_chave_info1(maior));
      }
    } else {
      if (ehfolha((*no)->cen)) {
        juntar_nos_folhas_centro_direita(no);
      } else {
        juntar_nos_internos_centro_direita(no);
      }
      sucesso = 1;
    }
  }

  return sucesso;
}

int remover_no(Nobase **no, Nobase **pai, int chave) {

  int sucesso = 0;

  if (*no != NULL) {
    if (chave == devolver_chave_info1((*no))) {
      sucesso = remover_no_info1(no, pai);
    } else if ((*no)->num_infos == 2 && chave == devolver_chave_info2((*no))) {
      sucesso = remover_no_info2(no);
    } else if (chave < devolver_chave_info1((*no))) {
      sucesso = remover_no(&(*no)->esq, no, chave);
    } else if ((*no)->num_infos == 1 || chave < devolver_chave_info2((*no))) {
      sucesso = remover_no(&(*no)->cen, no, chave);
    } else {
      sucesso = remover_no(&(*no)->dir, no, chave);
    }
  }

  return sucesso;
}

int remover(Nobase **raiz, int chave) {
  int sucesso = remover_no(raiz, NULL, chave);

  if (*raiz != NULL && (*raiz)->num_infos == 0) {
    Nobase *aux = *raiz;

    if ((*raiz)->esq != NULL) {
      *raiz = (*raiz)->esq;
    } else if ((*raiz)->cen != NULL) {
      *raiz = (*raiz)->cen;
    } else {
      *raiz = NULL;
    }

    free(aux);
  }

  return sucesso;
}

void imprimir_em_ordem(Nobase *no) {
  if (no != NULL) {
    imprimir_em_ordem(no->esq);

    if (no->num_infos >= 1) {
      printf("%d ", devolver_chave_info1(no));
    }

    imprimir_em_ordem(no->cen);

    if (no->num_infos == 2) {
      printf("%d ", devolver_chave_info2(no));
      imprimir_em_ordem(no->dir);
    }
  }
}