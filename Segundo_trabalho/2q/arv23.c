#include "arv23.h"

#include <stdio.h>
#include <stdlib.h>

/* ═══════════════════════════════════════════════════════════════
   Funções base da árvore 2-3
   ═══════════════════════════════════════════════════════════════ */

int buscar_chave_tipo(Dado info, Tipo_dado tipo) {
  int chave;
  if (tipo == ALUNO)
    chave = info.info_aluno.matricula;
  if (tipo == CURSO)
    chave = info.info_curso.cod_curso;
  /* DISCIPLINA */
  chave = info.info_disciplina.cod_disciplinas;

  return chave;
}

/* Versão pública do .h — sem tipo explícito.
   Como a union não tem tag, esta versão não tem como deduzir o tipo
   sozinha. Use buscar_chave_tipo() internamente; esta existe apenas
   para satisfazer a assinatura declarada no .h original. */
int buscar_chave(Dado info) { return info.info_aluno.matricula; }

int ehfolha(Nobase *no) {
  int folha = 0;
  if (no != NULL) {

    if ((no->esq == NULL && no->cen == NULL && no->dir == NULL)) {
      folha = 1;
    }
  }
  return folha;
}

Nobase *buscar_menor_elemento(Nobase *no) {
  Nobase *menor = NULL;

  if (no != NULL) {
    menor = no;
    while (menor->esq != NULL)
      menor = menor->esq;
  }

  return menor;
}

Dado *buscar_conteudo(Nobase *subArvore, int chave) {

  Dado *conteudo = NULL;

    if (subArvore != NULL){

      int chave1 = buscar_chave_tipo(subArvore->info1, subArvore->tipo);

    if (chave == chave1)
      conteudo= &subArvore->info1;
    if (subArvore->num_infos == 2 &&
        chave == buscar_chave_tipo(subArvore->info2, subArvore->tipo))
      conteudo = &subArvore->info2;
    if (chave < chave1)
      return buscar_conteudo(subArvore->esq, chave);
    if (subArvore->num_infos == 1 ||
        chave < buscar_chave_tipo(subArvore->info2, subArvore->tipo))
      conteudo = buscar_conteudo(subArvore->cen, chave);
    conteudo = buscar_conteudo(subArvore->dir, chave);


    }

    return conteudo;
  
}

Nobase *criar_no(Dado info, Nobase *filho_esquerdo, Nobase *filho_centro) {
  Nobase *novo = (Nobase *)malloc(sizeof(Nobase));
  if (novo) {
    novo->info1 = info;
    novo->num_infos = 1;
    novo->esq = filho_esquerdo;
    novo->cen = filho_centro;
    novo->dir = NULL;
  }
  return novo;
}

void adicionar_infor(Nobase **atual, Dado info, Nobase *filho) {
  int chave_nova = buscar_chave_tipo(info, (*atual)->tipo);
  int chave1 = buscar_chave_tipo((*atual)->info1, (*atual)->tipo);

  if (chave_nova > chave1) {
    (*atual)->info2 = info;
    (*atual)->dir = filho;
  } else {
    (*atual)->info2 = (*atual)->info1;
    (*atual)->info1 = info;
    (*atual)->dir = (*atual)->cen;
    (*atual)->cen = filho;
  }
  (*atual)->num_infos = 2;
}

Nobase *quebra_no(Nobase **no, Dado info, Dado *sobe, Nobase *filho) {
  Nobase *maior;
  int chave = buscar_chave_tipo(info, (*no)->tipo);
  int chave1 = buscar_chave_tipo((*no)->info1, (*no)->tipo);
  int chave2 = buscar_chave_tipo((*no)->info2, (*no)->tipo);

  if (chave > chave2) {
    *sobe = (*no)->info2;
    maior = criar_no(info, (*no)->dir, filho);
  } else if (chave > chave1) {
    *sobe = info;
    maior = criar_no((*no)->info2, filho, (*no)->dir);
  } else {
    *sobe = (*no)->info1;
    (*no)->info1 = info;
    maior = criar_no((*no)->info2, (*no)->cen, (*no)->dir);
  }
  (*no)->num_infos = 1;
  (*no)->dir = NULL;
  return maior;
}

Nobase *inserir_no(Nobase *pai, Nobase **subArvore, Dado info, Dado *sobe,
                   int *resp) {
  Nobase *maior = NULL;

  if (*subArvore == NULL) {
    *subArvore = criar_no(info, NULL, NULL);
    *resp = 1;
  } else {
    int chave = buscar_chave_tipo(info, (*subArvore)->tipo);
    int chave1 = buscar_chave_tipo((*subArvore)->info1, (*subArvore)->tipo);

    if (ehfolha(*subArvore)) {
      if ((*subArvore)->num_infos == 1) {
        adicionar_infor(subArvore, info, NULL);
        *resp = 1;
      } else {
        maior = quebra_no(subArvore, info, sobe, NULL);
        if (pai == NULL) {
          *subArvore = criar_no(*sobe, *subArvore, maior);
          maior = NULL;
          *resp = 1;
        }
      }
    } else {
      if (chave < chave1)
        maior = inserir_no(*subArvore, &(*subArvore)->esq, info, sobe, resp);
      else if ((*subArvore)->num_infos == 1 ||
               chave <
                   buscar_chave_tipo((*subArvore)->info2, (*subArvore)->tipo))
        maior = inserir_no(*subArvore, &(*subArvore)->cen, info, sobe, resp);
      else
        maior = inserir_no(*subArvore, &(*subArvore)->dir, info, sobe, resp);

      if (maior != NULL) {
        if ((*subArvore)->num_infos == 1) {
          adicionar_infor(subArvore, *sobe, maior);
          *resp = 1;
        } else {
          maior = quebra_no(subArvore, *sobe, sobe, maior);
          if (pai == NULL) {
            *subArvore = criar_no(*sobe, *subArvore, maior);
            maior = NULL;
            *resp = 1;
          }
        }
      }
    }
  }
  return maior;
}

/*
    (1) Imprimir matrícula e nome dos alunos de um determinado curso.
*/
void imprimir_matricula_nome_alunos(Nobase *alunos, int cod_curso) {

  if (alunos != NULL) {

    imprimir_matricula_nome_alunos(alunos->esq, cod_curso);

    if (alunos->info1.info_aluno.cod_curso == cod_curso) {

      printf("Matricula : %d\n", alunos->info1.info_aluno.matricula);

      printf("Nome : %s\n", alunos->info1.info_aluno.nome);
    }

    imprimir_matricula_nome_alunos(alunos->cen, cod_curso);

    if (alunos->num_infos == 2) {

      if (alunos->info2.info_aluno.cod_curso == cod_curso) {

        printf("Matricula : %d\n", alunos->info2.info_aluno.matricula);

        printf("Nome : %s\n", alunos->info2.info_aluno.nome);
      }

      imprimir_matricula_nome_alunos(alunos->dir, cod_curso);
    }
  }
}

//---------------------------------------------------------------------

/*
    (2) Imprimir matricula e nome dos alunos de um determinado curso
    que entraram em um determinado ano.
*/
void imprimir_matricula_nome_alunos_curso_ano(Nobase *alunos, int cod_curso,
                                              int ano_ingresso) {
  if (alunos != NULL) {

    imprimir_matricula_nome_alunos_curso_ano(alunos->esq, cod_curso,
                                             ano_ingresso);

    if (alunos->info1.info_aluno.cod_curso == cod_curso &&
        alunos->info1.info_aluno.ano_ingresso == ano_ingresso) {

      printf("Matricula : %d\n", alunos->info1.info_aluno.matricula);

      printf("Nome : %s\n", alunos->info1.info_aluno.nome);
    }

    imprimir_matricula_nome_alunos_curso_ano(alunos->cen, cod_curso,
                                             ano_ingresso);

    if (alunos->num_infos == 2) {

      if (alunos->info2.info_aluno.cod_curso == cod_curso &&
          alunos->info2.info_aluno.ano_ingresso == ano_ingresso) {

        printf("Matricula : %d\n", alunos->info2.info_aluno.matricula);

        printf("Nome : %s\n", alunos->info2.info_aluno.nome);
      }

      imprimir_matricula_nome_alunos_curso_ano(alunos->dir, cod_curso,
                                               ano_ingresso);
    }
  }
}

// ------------------------------------------------------------------------------------
// Questão 3

/*
    (3) Mostrar quantos alunos tem um determinado curso.
*/

void cont_alunos(Nobase *alunos, int cod_curso, int *quant) {

  if (alunos != NULL) {

    cont_alunos(alunos->esq, cod_curso, quant);

    if (alunos->info1.info_aluno.cod_curso == cod_curso) {

      printf("Matricula : %d\n", alunos->info1.info_aluno.matricula);

      printf("Nome : %s\n", alunos->info1.info_aluno.nome);

      *quant += 1;
    }

    cont_alunos(alunos->cen, cod_curso, quant);

    if (alunos->num_infos == 2) {

      if (alunos->info2.info_aluno.cod_curso == cod_curso) {

        printf("Matricula : %d\n", alunos->info2.info_aluno.matricula);

        printf("Nome : %s\n", alunos->info2.info_aluno.nome);

        *quant += 1;
      }

      cont_alunos(alunos->dir, cod_curso, quant);
    }
  }
}

void quante_alunos_curso(Nobase *alunos, int cod_curso) {

  int quant_alunos = 0;

  if (alunos != NULL) {

    cont_alunos(alunos, cod_curso, &quant_alunos);

    printf("O curso com o codigo : %d possui %d aluno(s)\n", cod_curso,
           quant_alunos);
  }
}

// ------------------------------------------------------------------------------------

// Questao 4
//---------------------------------------------------------------------
/*
    (4) Imprimir a árvore de cursos em ordem crescente pelo código do curso.
*/

void imprimir_curso_info(Dado info) {
  printf("\nCodigo do curso : %d\n", info.info_curso.cod_curso);

  printf("Nome do curso : %s\n", info.info_curso.nome_curso);

  printf("Quantidade de blocos do curso : %d\n", info.info_curso.quant_blocos);

  printf("Numero de semanas do curso : %d\n", info.info_curso.num_semanas);

  if (info.info_curso.endereço_disciplina != NULL) {
    printf("Disciplinas do curso : \n");

    imprimir_disciplinas_cresente(info.info_curso.endereço_disciplina);
  }
}

void imprimir_cursos_cresente(Nobase *cursos) {
  if (cursos != NULL) {

    imprimir_cursos_cresente(cursos->esq);

    imprimir_curso_info(cursos->info1);

    imprimir_cursos_cresente(cursos->cen);

    if (cursos->num_infos == 2) {

      imprimir_curso_info(cursos->info2);

      imprimir_cursos_cresente(cursos->dir);
    }
  }
}

// ------------------------------------------------------------------------------------

// Questao 5
//---------------------------------------------------------------------
/*
    Busca um curso pelo código na árvore 2-3.
*/
Nobase *busca(Nobase *no, int cod) {

  Nobase *achou = NULL;

  if (no != NULL) {

    if (no->info1.info_curso.cod_curso == cod) {

      achou = no;
    } else if (no->num_infos == 2 && no->info2.info_curso.cod_curso == cod) {

      achou = no;
    } else if (cod < no->info1.info_curso.cod_curso) {

      achou = busca(no->esq, cod);
    } else if (no->num_infos == 1 || cod < no->info2.info_curso.cod_curso) {

      achou = busca(no->cen, cod);
    } else {

      achou = busca(no->dir, cod);
    }
  }

  return achou;
}

/*
    (5) Imprimir os dados de um curso dado o código do mesmo.
*/
void imprimir_curso_codigo(Nobase *cursos, int cod_curso) {

  if (cursos != NULL) {

    Nobase *curso_achou;

    curso_achou = busca(cursos, cod_curso);

    if (curso_achou != NULL) {

      if (curso_achou->info1.info_curso.cod_curso == cod_curso) {

        imprimir_curso_info(curso_achou->info1);
      } else if (curso_achou->num_infos == 2 &&
                 curso_achou->info2.info_curso.cod_curso == cod_curso) {

        imprimir_curso_info(curso_achou->info2);
      }
    }
  }
}

//----------------------------------------------------------------------
// Questão 6
//---------------------------------------------------------------------
/*
    (6) Imprimir todos os cursos com a mesma quantidade de blocos,
    onde o usuário informa a quantidade de blocos.
*/
void imprimir_curso_iguais_quant_blocos(Nobase *cursos, int quant_blocos) {

  if (cursos != NULL) {

    imprimir_curso_iguais_quant_blocos(cursos->esq, quant_blocos);

    if (cursos->info1.info_curso.quant_blocos == quant_blocos) {

      imprimir_curso_info(cursos->info1);
    }

    imprimir_curso_iguais_quant_blocos(cursos->cen, quant_blocos);

    if (cursos->num_infos == 2) {

      if (cursos->info2.info_curso.quant_blocos == quant_blocos) {

        imprimir_curso_info(cursos->info2);
      }

      imprimir_curso_iguais_quant_blocos(cursos->dir, quant_blocos);
    }
  }
}

//----------------------------------------------------------------------
// Questão 7
//---------------------------------------------------------------------

/*
    (7) Imprimir a árvore de disciplinas em ordem crescente
    pelo código das disciplinas dado o código do curso.
*/

void imprimir_disciplinas_cresente(Nobase *disciplinas) {

  if (disciplinas != NULL) {

    imprimir_disciplinas_cresente(disciplinas->esq);

    imprimir_disciplina_info(disciplinas->info1);

    imprimir_disciplinas_cresente(disciplinas->cen);

    if (disciplinas->num_infos == 2) {

      imprimir_disciplina_info(disciplinas->info2);

      imprimir_disciplinas_cresente(disciplinas->dir);
    }
  }
}

void imprimir_disciplinas_do_curso(Nobase *cursos, int cod_curso) {

  if (cursos != NULL) {

    Nobase *curso_achou;

    curso_achou = busca(cursos, cod_curso);

    if (curso_achou != NULL) {

      if (curso_achou->info1.info_curso.cod_curso == cod_curso) {

        imprimir_disciplinas_cresente(
            curso_achou->info1.info_curso.endereço_disciplina);
      } else if (curso_achou->num_infos == 2 &&
                 curso_achou->info2.info_curso.cod_curso == cod_curso) {

        imprimir_disciplinas_cresente(
            curso_achou->info2.info_curso.endereço_disciplina);
      }
    }
  }
}

//----------------------------------------------------------------------
/*
    Imprime os dados de uma disciplina armazenada em um Dado.
*/
void imprimir_disciplina_info(Dado info) {
  printf("Codigo da disciplina : %d\n", info.info_disciplina.cod_disciplinas);

  printf("Nome da disciplina : %s\n", info.info_disciplina.nome_disciplina);

  printf("Bloco da disciplina : %d\n", info.info_disciplina.bloco);

  printf("Carga horaria da disciplina : %d\n",
         info.info_disciplina.carga_horaria);
}

/*
    (8) Imprimir os dados de uma disciplina dado o código dela
    e o código do curso ao qual ela pertence.
*/
void imprimir_disciplina_do_curso(Nobase *cursos, int cod_curso,
                                  int cod_disciplina) {
  if (cursos != NULL) {
    Nobase *curso_achou = busca(cursos, cod_curso);

    if (curso_achou != NULL) {
      Nobase *arvore_disciplinas = NULL;

      if (curso_achou->info1.info_curso.cod_curso == cod_curso) {
        arvore_disciplinas = curso_achou->info1.info_curso.endereço_disciplina;
      } else if (curso_achou->num_infos == 2 &&
                 curso_achou->info2.info_curso.cod_curso == cod_curso) {
        arvore_disciplinas = curso_achou->info2.info_curso.endereço_disciplina;
      }

      if (arvore_disciplinas != NULL) {
        Nobase *disciplina_achou = busca(arvore_disciplinas, cod_disciplina);

        if (disciplina_achou != NULL) {
          if (disciplina_achou->info1.info_disciplina.cod_disciplinas ==
              cod_disciplina) {
            imprimir_disciplina_info(disciplina_achou->info1);
          } else if (disciplina_achou->num_infos == 2 &&
                     disciplina_achou->info2.info_disciplina.cod_disciplinas ==
                         cod_disciplina) {
            imprimir_disciplina_info(disciplina_achou->info2);
          }
        }
      }
    }
  }
}

//----------------------------------------------------------------------
// Questão 9
//---------------------------------------------------------------------
/*
    (9) Imprimir as disciplinas de um determinado bloco de um curso,
    dado o bloco e o código do curso.
*/

void imprimir_disciplinas_bloco(Nobase *disciplinas, int bloco) {
  if (disciplinas != NULL) {

    imprimir_disciplinas_bloco(disciplinas->esq, bloco);

    if (disciplinas->info1.info_disciplina.bloco == bloco) {
      imprimir_disciplina_info(disciplinas->info1);
    }

    imprimir_disciplinas_bloco(disciplinas->cen, bloco);

    if (disciplinas->num_infos == 2) {

      if (disciplinas->info2.info_disciplina.bloco == bloco) {
        imprimir_disciplina_info(disciplinas->info2);
      }

      imprimir_disciplinas_bloco(disciplinas->dir, bloco);
    }
  }
}

void imprimir_disciplinas_bloco_curso(Nobase *cursos, int cod_curso,
                                      int num_bloco) {
  if (cursos != NULL) {

    Nobase *curso_achou = busca(cursos, cod_curso);

    if (curso_achou != NULL) {

      Nobase *arvore_disciplinas = NULL;

      if (curso_achou->info1.info_curso.cod_curso == cod_curso) {
        arvore_disciplinas = curso_achou->info1.info_curso.endereço_disciplina;
      } else if (curso_achou->num_infos == 2 &&
                 curso_achou->info2.info_curso.cod_curso == cod_curso) {
        arvore_disciplinas = curso_achou->info2.info_curso.endereço_disciplina;
      }

      if (arvore_disciplinas != NULL) {
        imprimir_disciplinas_bloco(arvore_disciplinas, num_bloco);
      }
    }
  }
}

//----------------------------------------------------------------------
// Questão 10
//---------------------------------------------------------------------
/*
    (10) Imprimir todas as disciplinas de um determinado curso
    com a mesma carga horária.
*/

void imprimir_disciplinas_carga_horaria(Nobase *disciplinas,
                                        int carga_horaria) {
  if (disciplinas != NULL) {

    imprimir_disciplinas_carga_horaria(disciplinas->esq, carga_horaria);

    if (disciplinas->info1.info_disciplina.carga_horaria == carga_horaria) {

      imprimir_disciplina_info(disciplinas->info1);
    }

    imprimir_disciplinas_carga_horaria(disciplinas->cen, carga_horaria);

    if (disciplinas->num_infos == 2) {

      if (disciplinas->info2.info_disciplina.carga_horaria == carga_horaria) {

        imprimir_disciplina_info(disciplinas->info2);
      }

      imprimir_disciplinas_carga_horaria(disciplinas->dir, carga_horaria);
    }
  }
}

void imprimir_disciplinas_curso_carga_horaria(Nobase *cursos, int cod_curso,
                                              int carga_horaria) {
  if (cursos != NULL) {

    Nobase *curso_achou = busca(cursos, cod_curso);

    if (curso_achou != NULL) {

      Nobase *arvore_disciplinas = NULL;

      if (curso_achou->info1.info_curso.cod_curso == cod_curso) {
        arvore_disciplinas = curso_achou->info1.info_curso.endereço_disciplina;
      } else if (curso_achou->num_infos == 2 &&
                 curso_achou->info2.info_curso.cod_curso == cod_curso) {
        arvore_disciplinas = curso_achou->info2.info_curso.endereço_disciplina;
      }

      if (arvore_disciplinas != NULL) {
        imprimir_disciplinas_carga_horaria(arvore_disciplinas, carga_horaria);
      }
    }
  }
}