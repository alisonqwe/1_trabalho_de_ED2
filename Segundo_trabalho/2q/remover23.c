#include "remover23.h"
#include "arv23.c"

#include <stdio.h>
#include <stdlib.h>
#define MAX_NOME 100

int altura_simples(Nobase *no) {
  if (no == NULL)
    return 0;

  if (ehfolha(no))
    return 1;

  return 1 + altura_simples(no->esq);
}

Nobase *criar_no_com_info(Dado info, Tipo_dado tipo) {
  Nobase *novo = (Nobase *)malloc(sizeof(Nobase));

  if (novo != NULL) {
    novo->tipo = tipo;
    novo->info1 = info;
    novo->num_infos = 1;

    novo->esq = NULL;
    novo->cen = NULL;
    novo->dir = NULL;
  }

  return novo;
}

int corrigir_altura_esquerda(Nobase **no) {
  int corrigiu = 0;

  if (no != NULL && *no != NULL) {

    Nobase *esq = (*no)->esq;
    Nobase *cen = (*no)->cen;

    if (esq != NULL && cen != NULL) {

      int h_esq = altura_simples(esq);
      int h_cen = altura_simples(cen);

      if (h_esq < h_cen) {

        /*
          CASO A:
          Pai com 1 info.

          Exemplo:
              [50]
             /    \
          baixo   [70]

          Vira:
              [50 | 70]
        */
        if ((*no)->num_infos == 1 && cen->num_infos == 1) {

          (*no)->info2 = cen->info1;
          (*no)->num_infos = 2;

          (*no)->cen = cen->esq;
          (*no)->dir = cen->cen;

          free(cen);

          corrigiu = 1;
        }

        /*
          CASO B:
          Pai com 2 infos e filho esquerdo ficou mais baixo.

          Exemplo do seu erro:

              [50 | 70]
             /    |     \
        [20|30] [60]   [80]
                /  \   /  \
              [55][65][75][85]

          Vira:

              [70]
             /    \
        [50 | 60] [80]
        /   |   \ /  \
     [20|30][55][65][75][85]
        */
        else if ((*no)->num_infos == 2 && cen->num_infos == 1) {

          Nobase *novo_esq = criar_no_com_info((*no)->info1, (*no)->tipo);

          if (novo_esq != NULL) {

            novo_esq->info1 = (*no)->info1;
            novo_esq->info2 = cen->info1;
            novo_esq->num_infos = 2;

            novo_esq->esq = esq;
            novo_esq->cen = cen->esq;
            novo_esq->dir = cen->cen;

            (*no)->info1 = (*no)->info2;
            (*no)->num_infos = 1;

            (*no)->esq = novo_esq;
            (*no)->cen = (*no)->dir;
            (*no)->dir = NULL;

            free(cen);

            corrigiu = 1;
          }
        }
      }
    }
  }

  return corrigiu;
}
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

    /*
      Pai desce para esquerda.
    */
    esq->info2 = cen->info1;
    esq->num_infos = 2;

    free(cen);

    /*
      Se pai tinha 2 infos,
      reorganiza.
    */
    if ((*pai)->num_infos == 2) {

        (*pai)->info1 = (*pai)->info2;

        (*pai)->cen = (*pai)->dir;
        (*pai)->dir = NULL;

        (*pai)->num_infos = 1;
    }
    else {

        /*
          Pai ficou vazio.
          A raiz resolve depois.
        */
        (*pai)->num_infos = 0;
        (*pai)->cen = NULL;
    }
}
// certo
void juntar_nos_folhas_centro_direita(Nobase **pai) {

    Nobase *cen = (*pai)->cen;
    Nobase *dir = (*pai)->dir;

    /*
      A chave do pai desce
      para o centro.
    */
    cen->info2 = (*pai)->info2;
    cen->num_infos = 2;

    free(dir);
    (*pai)->dir = NULL;

    /*
      Pai perde uma info.
    */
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
  if ((*pai)->num_infos == 2) {
    (*pai)->info1 = (*pai)->info2;
    (*pai)->cen = (*pai)->dir;
    (*pai)->dir = NULL;
    (*pai)->num_infos = 1;
  } else {
    (*pai)->num_infos = 0;
  }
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
int juntar_no_esquerda_centro_removendo_info1(Nobase **no) {
  int sucesso = 0;

  Nobase *esq = (*no)->esq;
  Nobase *cen = (*no)->cen;

  if (esq != NULL && cen != NULL && ehfolha(esq) && ehfolha(cen)) {

    (*no)->info1 = esq->info1;
    (*no)->info2 = cen->info1;
    (*no)->num_infos = 2;

    (*no)->esq = NULL;
    (*no)->cen = NULL;
    (*no)->dir = NULL;

    free(esq);
    free(cen);

    sucesso = 1;
  }

  return sucesso;
}
int remover_no_info1(Nobase **no, Nobase **pai) {
  int sucesso = 0;

  if (ehfolha(*no)) {

    sucesso = remover_folha_info1(no, pai);

  } else {

    /*
      Se o centro tem sobra, usa o menor da direita.
    */
    if (contar_infos((*no)->cen) > 3) {

      Nobase *menor = buscar_menor((*no)->cen);

      if (menor != NULL) {
        (*no)->info1 = menor->info1;
        sucesso = remover_no(&((*no)->cen), no, devolver_chave_info1(menor));
      }

    } else {

      /*
        Centro fraco.

        Se esq e cen são folhas, não chama preparar.
        Junta os filhos no próprio nó, removendo o info1.
      */
      if (ehfolha((*no)->esq) && ehfolha((*no)->cen)) {

        sucesso = juntar_no_esquerda_centro_removendo_info1(no);

      } else {

        /*
          Se é raiz e não são folhas, usa seu tratamento da raiz.
        */
        if (pai == NULL || *pai == NULL) {
          sucesso = juntar_raiz_esquerda_centro(no);
        } else {
          sucesso = preparar_esquerda_centro_direita_info1(no, pai);
        }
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

        /*
         =====================================================
         CASO 1: A chave está no info1 do nó atual
         =====================================================
        */
        if (chave == devolver_chave_info1((*no))) {

            sucesso = remover_no_info1(no, pai);
        }

        /*
         =====================================================
         CASO 2: A chave está no info2 do nó atual
         =====================================================
        */
        else if ((*no)->num_infos == 2 &&
                 chave == devolver_chave_info2((*no))) {

            sucesso = remover_no_info2(no);
        }

        /*
         =====================================================
         CASO 3: Descer para ESQUERDA
         =====================================================
        */
        else if (chave < devolver_chave_info1((*no))) {

            /*
             Antes de descer:
             verifica se o filho esquerdo pode ficar
             abaixo do mínimo.
            */
            if ((*no)->esq != NULL &&
                contar_infos((*no)->esq) <= 3) {

                /*
                 Tenta emprestar do centro.
                */
                if ((*no)->cen != NULL &&
                    contar_infos((*no)->cen) > 3) {

                    if (ehfolha((*no)->esq)) {
                        emprestar_folha_cen_para_esq(no);
                    }
                }
                else {

                    /*
                     Se não pode emprestar,
                     junta esquerda + centro.
                    */
                    juntar_folhas_esquerda_centro(no);
                }
            }

            sucesso =
                remover_no(&(*no)->esq, no, chave);
        }

        /*
         =====================================================
         CASO 4: Descer para CENTRO
         =====================================================
        */
        else if ((*no)->num_infos == 1 ||
                 chave < devolver_chave_info2((*no))) {

            /*
             Centro pode ficar abaixo do mínimo?
            */
            if ((*no)->cen != NULL &&
                contar_infos((*no)->cen) <= 3) {

                /*
                 tenta esquerda
                */
                if ((*no)->esq != NULL &&
                    contar_infos((*no)->esq) > 3) {

                    if (ehfolha((*no)->cen)) {
                        emprestar_folha_esq_para_cen(no);
                    }
                }

                /*
                 tenta direita
                */
                else if ((*no)->num_infos == 2 &&
                         (*no)->dir != NULL &&
                         contar_infos((*no)->dir) > 3) {

                    if (ehfolha((*no)->cen)) {
                        emprestar_folha_dir_para_cen(no);
                    }
                }

                /*
                 Não pode emprestar → merge
                */
                else {

                    if ((*no)->num_infos == 2) {

                        juntar_nos_folhas_centro_direita(no);

                    } else {

                        juntar_folhas_esquerda_centro(no);
                    }
                }
            }

            sucesso =
                remover_no(&(*no)->cen, no, chave);
        }

        /*
         =====================================================
         CASO 5: Descer para DIREITA
         =====================================================
        */
        else {

            /*
             Filho direito vai ficar abaixo do mínimo?
            */
            if ((*no)->dir != NULL &&
                contar_infos((*no)->dir) <= 3) {

                /*
                 tenta emprestar do centro
                */
                if ((*no)->cen != NULL &&
                    contar_infos((*no)->cen) > 3) {

                    if (ehfolha((*no)->dir)) {
                        emprestar_folha_cen_para_dir(no);
                    }
                }

                /*
                 não conseguiu → junta
                */
                else {

                    juntar_nos_folhas_centro_direita(no);
                }
            }

            sucesso =
                remover_no(&(*no)->dir, no, chave);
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

// =============================================================
// BLOCO COMPLETO DE TESTE PARA REMOCAO EM ARVORE 2-3
// Cole este bloco DEPOIS da sua funcao imprimir_em_ordem()
// =============================================================

int chave_dado_teste(Dado d, Tipo_dado tipo) {
  if (tipo == ALUNO) {
    return d.info_aluno.matricula;
  } else if (tipo == CURSO) {
    return d.info_curso.cod_curso;
  } else {
    return d.info_disciplina.cod_disciplinas;
  }
}

Dado criar_dado_aluno_teste(int matricula) {
  Dado d;

  d.info_aluno.matricula = matricula;
  d.info_aluno.cod_curso = 0;
  d.info_aluno.ano_ingresso = 2024;
  d.info_aluno.semestre_ingresso = 1;

  snprintf(d.info_aluno.nome, MAX_NOME, "Aluno %d", matricula);

  return d;
}

Nobase *criar_no_teste(Dado info, Tipo_dado tipo) {
  Nobase *novo = (Nobase *)malloc(sizeof(Nobase));

  if (novo != NULL) {
    novo->tipo = tipo;
    novo->info1 = info;
    novo->num_infos = 1;

    novo->esq = NULL;
    novo->cen = NULL;
    novo->dir = NULL;
  }

  return novo;
}

// =============================================================
// INSERCAO APENAS PARA TESTE
// =============================================================

typedef struct {
  int subiu;
  Dado info_sobe;
  Nobase *dir;
} ResultadoInsercaoTeste;

void ordenar_3_infos_teste(Dado infos[], Tipo_dado tipo) {
  for (int i = 0; i < 2; i++) {
    for (int j = i + 1; j < 3; j++) {
      if (chave_dado_teste(infos[i], tipo) > chave_dado_teste(infos[j], tipo)) {
        Dado temp = infos[i];
        infos[i] = infos[j];
        infos[j] = temp;
      }
    }
  }
}

ResultadoInsercaoTeste inserir_rec_teste(Nobase *no, Dado info,
                                         Tipo_dado tipo) {
  ResultadoInsercaoTeste res;
  res.subiu = 0;
  res.dir = NULL;

  int chave = chave_dado_teste(info, tipo);

  if (chave == devolver_chave_info1(no)) {
    return res;
  }

  if (no->num_infos == 2 && chave == devolver_chave_info2(no)) {
    return res;
  }

  // Caso folha
  if (ehfolha(no)) {

    if (no->num_infos == 1) {
      if (chave < devolver_chave_info1(no)) {
        no->info2 = no->info1;
        no->info1 = info;
      } else {
        no->info2 = info;
      }

      no->num_infos = 2;
      return res;
    }

    Dado infos[3];
    infos[0] = no->info1;
    infos[1] = no->info2;
    infos[2] = info;

    ordenar_3_infos_teste(infos, tipo);

    no->info1 = infos[0];
    no->num_infos = 1;
    no->esq = NULL;
    no->cen = NULL;
    no->dir = NULL;

    Nobase *novo_dir = criar_no_teste(infos[2], tipo);

    res.subiu = 1;
    res.info_sobe = infos[1];
    res.dir = novo_dir;

    return res;
  }

  // Caso interno
  int pos;

  if (chave < devolver_chave_info1(no)) {
    pos = 0;
  } else if (no->num_infos == 1 || chave < devolver_chave_info2(no)) {
    pos = 1;
  } else {
    pos = 2;
  }

  Nobase *filho;

  if (pos == 0) {
    filho = no->esq;
  } else if (pos == 1) {
    filho = no->cen;
  } else {
    filho = no->dir;
  }

  ResultadoInsercaoTeste rfilho = inserir_rec_teste(filho, info, tipo);

  if (!rfilho.subiu) {
    return res;
  }

  Dado infos[3];
  Nobase *filhos[4];

  infos[0] = no->info1;
  filhos[0] = no->esq;
  filhos[1] = no->cen;
  filhos[2] = NULL;
  filhos[3] = NULL;

  int n_infos = no->num_infos;

  if (no->num_infos == 2) {
    infos[1] = no->info2;
    filhos[2] = no->dir;
  }

  for (int i = n_infos; i > pos; i--) {
    infos[i] = infos[i - 1];
  }

  infos[pos] = rfilho.info_sobe;

  for (int i = n_infos + 1; i > pos + 1; i--) {
    filhos[i] = filhos[i - 1];
  }

  filhos[pos + 1] = rfilho.dir;

  n_infos++;

  if (n_infos <= 2) {
    no->info1 = infos[0];

    if (n_infos == 2) {
      no->info2 = infos[1];
    }

    no->num_infos = n_infos;

    no->esq = filhos[0];
    no->cen = filhos[1];
    no->dir = filhos[2];

    res.subiu = 0;
    return res;
  }

  // Divide no com 3 infos
  no->info1 = infos[0];
  no->num_infos = 1;

  no->esq = filhos[0];
  no->cen = filhos[1];
  no->dir = NULL;

  Nobase *novo_dir = criar_no_teste(infos[2], tipo);

  novo_dir->esq = filhos[2];
  novo_dir->cen = filhos[3];
  novo_dir->dir = NULL;

  res.subiu = 1;
  res.info_sobe = infos[1];
  res.dir = novo_dir;

  return res;
}

int inserir_teste(Nobase **raiz, int matricula) {
  Dado info = criar_dado_aluno_teste(matricula);
  Tipo_dado tipo = ALUNO;

  if (*raiz == NULL) {
    *raiz = criar_no_teste(info, tipo);
    return 1;
  }

  ResultadoInsercaoTeste res = inserir_rec_teste(*raiz, info, tipo);

  if (res.subiu) {
    Nobase *nova_raiz = criar_no_teste(res.info_sobe, tipo);

    nova_raiz->esq = *raiz;
    nova_raiz->cen = res.dir;
    nova_raiz->dir = NULL;

    *raiz = nova_raiz;
  }

  return 1;
}

// =============================================================
// IMPRESSAO DA ESTRUTURA
// =============================================================

void imprimir_estrutura(Nobase *no, int nivel) {
  if (no == NULL)
    return;

  for (int i = 0; i < nivel; i++) {
    printf("   ");
  }

  if (no->num_infos == 1) {
    printf("[%d]\n", devolver_chave_info1(no));
  } else {
    printf("[%d | %d]\n", devolver_chave_info1(no), devolver_chave_info2(no));
  }

  imprimir_estrutura(no->esq, nivel + 1);
  imprimir_estrutura(no->cen, nivel + 1);
  imprimir_estrutura(no->dir, nivel + 1);
}

// =============================================================
// BUSCA PARA VERIFICAR SE REMOVEU MESMO
// =============================================================

int buscar_chave_teste(Nobase *no, int chave) {
  if (no == NULL)
    return 0;

  if (chave == devolver_chave_info1(no)) {
    return 1;
  }

  if (no->num_infos == 2 && chave == devolver_chave_info2(no)) {
    return 1;
  }

  if (chave < devolver_chave_info1(no)) {
    return buscar_chave_teste(no->esq, chave);
  }

  if (no->num_infos == 1 || chave < devolver_chave_info2(no)) {
    return buscar_chave_teste(no->cen, chave);
  }

  return buscar_chave_teste(no->dir, chave);
}

// =============================================================
// VALIDADORES DA ARVORE 2-3
// =============================================================

int validar_ordem_teste(Nobase *no, int min, int max) {
  if (no == NULL)
    return 1;

  int k1 = devolver_chave_info1(no);

  if (k1 <= min || k1 >= max) {
    printf("\nERRO DE ORDEM: info1 = %d fora do intervalo (%d, %d)\n", k1, min,
           max);
    return 0;
  }

  if (no->num_infos == 2) {
    int k2 = devolver_chave_info2(no);

    if (k2 <= k1 || k2 >= max) {
      printf("\nERRO DE ORDEM: info2 = %d invalido\n", k2);
      return 0;
    }

    return validar_ordem_teste(no->esq, min, k1) &&
           validar_ordem_teste(no->cen, k1, k2) &&
           validar_ordem_teste(no->dir, k2, max);
  }

  return validar_ordem_teste(no->esq, min, k1) &&
         validar_ordem_teste(no->cen, k1, max);
}

int validar_num_infos_teste(Nobase *no) {
  if (no == NULL)
    return 1;

  if (no->num_infos < 1 || no->num_infos > 2) {
    printf("\nERRO: no com num_infos invalido: %d\n", no->num_infos);
    return 0;
  }

  return validar_num_infos_teste(no->esq) && validar_num_infos_teste(no->cen) &&
         validar_num_infos_teste(no->dir);
}

int validar_ponteiros_teste(Nobase *no) {
  if (no == NULL)
    return 1;

  int folha = ehfolha(no);

  if (folha) {
    if (no->esq != NULL || no->cen != NULL || no->dir != NULL) {
      printf("\nERRO: folha com filhos.\n");
      return 0;
    }
  } else {
    if (no->num_infos == 1) {
      if (no->esq == NULL || no->cen == NULL || no->dir != NULL) {
        printf("\nERRO: no interno com 1 info deve ter esq e cen, e nao deve "
               "ter dir.\n");
        printf("No: %d\n", devolver_chave_info1(no));
        return 0;
      }
    } else {
      if (no->esq == NULL || no->cen == NULL || no->dir == NULL) {
        printf("\nERRO: no interno com 2 infos deve ter esq, cen e dir.\n");
        printf("No: %d | %d\n", devolver_chave_info1(no),
               devolver_chave_info2(no));
        return 0;
      }
    }
  }

  return validar_ponteiros_teste(no->esq) && validar_ponteiros_teste(no->cen) &&
         validar_ponteiros_teste(no->dir);
}

int altura_folhas_teste(Nobase *no) {
  if (no == NULL)
    return 0;

  if (ehfolha(no)) {
    return 1;
  }

  int h_esq = altura_folhas_teste(no->esq);
  int h_cen = altura_folhas_teste(no->cen);

  if (h_esq == -1 || h_cen == -1)
    return -1;

  if (no->num_infos == 1) {
    if (h_esq != h_cen) {
      printf("\nERRO: folhas em niveis diferentes.\n");
      printf("No com chave: %d\n", devolver_chave_info1(no));
      return -1;
    }

    return h_esq + 1;
  }

  int h_dir = altura_folhas_teste(no->dir);

  if (h_dir == -1)
    return -1;

  if (h_esq != h_cen || h_esq != h_dir) {
    printf("\nERRO: folhas em niveis diferentes.\n");
    printf("No com chaves: %d | %d\n", devolver_chave_info1(no),
           devolver_chave_info2(no));
    return -1;
  }

  return h_esq + 1;
}

int validar_arvore_teste(Nobase *raiz) {
  if (raiz == NULL)
    return 1;

  if (!validar_num_infos_teste(raiz))
    return 0;
  if (!validar_ponteiros_teste(raiz))
    return 0;
  if (!validar_ordem_teste(raiz, -999999, 999999))
    return 0;
  if (altura_folhas_teste(raiz) == -1)
    return 0;

  return 1;
}

// =============================================================
// LIBERAR MEMORIA
// =============================================================

void liberar_arvore(Nobase *no) {
  if (no == NULL)
    return;

  liberar_arvore(no->esq);
  liberar_arvore(no->cen);
  liberar_arvore(no->dir);

  free(no);
}

// =============================================================
// FUNCAO PARA TESTAR CADA REMOCAO
// =============================================================

void testar_remocao_teste(Nobase **raiz, int chave) {
  printf("\n----------------------------------\n");
  printf("Removendo: %d\n", chave);

  int existia_antes = buscar_chave_teste(*raiz, chave);

  printf("Antes em ordem: ");
  imprimir_em_ordem(*raiz);
  printf("\n");

  printf("Antes estrutura:\n");
  imprimir_estrutura(*raiz, 0);

  int sucesso = remover(raiz, chave);

  printf("\nRetorno da remocao: %d\n", sucesso);

  printf("Depois em ordem: ");
  imprimir_em_ordem(*raiz);
  printf("\n");

  printf("Depois estrutura:\n");
  imprimir_estrutura(*raiz, 0);

  if (existia_antes && buscar_chave_teste(*raiz, chave)) {
    printf("\nERRO: a chave %d ainda esta na arvore depois da remocao.\n",
           chave);
    exit(1);
  }

  if (!existia_antes && sucesso != 0) {
    printf("\nERRO: a chave %d nao existia, mas remover retornou sucesso.\n",
           chave);
    exit(1);
  }

  if (existia_antes && sucesso != 1) {
    printf("\nERRO: a chave %d existia, mas remover retornou 0.\n", chave);
    exit(1);
  }

  if (validar_arvore_teste(*raiz)) {
    printf("STATUS: ARVORE OK depois de remover %d\n", chave);
  } else {
    printf("STATUS: ERRO depois de remover %d\n", chave);
    exit(1);
  }
}

// =============================================================
// MAIN DE TESTE
// Se voce ja tiver outro main, comente ele e deixe so este para testar.
// =============================================================

int main() {
  Nobase *raiz = NULL;

  int chaves[] = {50, 20, 70, 10, 30, 60, 80, 5, 15, 25, 35, 55, 65, 75, 85};

  int qtd_chaves = sizeof(chaves) / sizeof(chaves[0]);

  printf("Inserindo valores:\n");

  for (int i = 0; i < qtd_chaves; i++) {
    printf("%d ", chaves[i]);
    inserir_teste(&raiz, chaves[i]);
  }

  printf("\n\nArvore inicial em ordem: ");
  imprimir_em_ordem(raiz);
  printf("\n");

  printf("Arvore inicial estrutura:\n");
  imprimir_estrutura(raiz, 0);

  if (!validar_arvore_teste(raiz)) {
    printf("ERRO: arvore inicial invalida.\n");
    liberar_arvore(raiz);
    return 1;
  }

  printf("Arvore inicial OK.\n");

  int remocoes[] = {5, 15, 10, 25, 35, 30, 20, 55, 65, 60, 75, 85, 80, 70, 50};

  int qtd_remocoes = sizeof(remocoes) / sizeof(remocoes[0]);

  for (int i = 0; i < qtd_remocoes; i++) {
    testar_remocao_teste(&raiz, remocoes[i]);
  }

  printf("\n\nTESTE ESPECIFICO 1 - remover centro de raiz simples\n");

  Nobase *r2 = criar_no_teste(criar_dado_aluno_teste(60), ALUNO);
  r2->esq = criar_no_teste(criar_dado_aluno_teste(50), ALUNO);
  r2->cen = criar_no_teste(criar_dado_aluno_teste(70), ALUNO);

  testar_remocao_teste(&r2, 70);

  printf("\n\nTESTE ESPECIFICO 2 - remover esquerda de raiz simples\n");

  Nobase *r3 = criar_no_teste(criar_dado_aluno_teste(60), ALUNO);
  r3->esq = criar_no_teste(criar_dado_aluno_teste(50), ALUNO);
  r3->cen = criar_no_teste(criar_dado_aluno_teste(70), ALUNO);

  testar_remocao_teste(&r3, 50);

  printf("\n\nTESTE ESPECIFICO 3 - remover info2 de raiz folha\n");

  Nobase *r4 = criar_no_teste(criar_dado_aluno_teste(60), ALUNO);
  r4->info2 = criar_dado_aluno_teste(70);
  r4->num_infos = 2;

  testar_remocao_teste(&r4, 70);

  printf("\n\nTESTE ESPECIFICO 4 - remover info1 de raiz folha\n");

  Nobase *r5 = criar_no_teste(criar_dado_aluno_teste(60), ALUNO);
  r5->info2 = criar_dado_aluno_teste(70);
  r5->num_infos = 2;

  testar_remocao_teste(&r5, 60);

  liberar_arvore(raiz);
  liberar_arvore(r2);
  liberar_arvore(r3);
  liberar_arvore(r4);
  liberar_arvore(r5);

  printf("\n\nTODOS OS TESTES PASSARAM.\n");

  return 0;
}