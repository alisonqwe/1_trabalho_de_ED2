#include "arv23.h"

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


/*
    (1) Imprimir matrícula e nome dos alunos de um determinado curso.
*/
void imprimir_matricula_nome_alunos(Nobase *alunos,
                                    int cod_curso) {

    if (alunos != NULL) {

        imprimir_matricula_nome_alunos(
            alunos->esq,
            cod_curso
        );

        if (alunos->info1.info_aluno.cod_curso ==
            cod_curso) {

            printf(
                "Matricula : %d\n",
                alunos->info1.info_aluno.matricula
            );

            printf(
                "Nome : %s\n",
                alunos->info1.info_aluno.nome
            );
        }

        imprimir_matricula_nome_alunos(
            alunos->cen,
            cod_curso
        );

        if (alunos->num_infos == 2) {

            if (alunos->info2.info_aluno.cod_curso ==
                cod_curso) {

                printf(
                    "Matricula : %d\n",
                    alunos->info2.info_aluno.matricula
                );

                printf(
                    "Nome : %s\n",
                    alunos->info2.info_aluno.nome
                );
            }

            imprimir_matricula_nome_alunos(
                alunos->dir,
                cod_curso
            );
        }
    }
}

//---------------------------------------------------------------------

/*
    (2) Imprimir matricula e nome dos alunos de um determinado curso
    que entraram em um determinado ano.
*/
void imprimir_matricula_nome_alunos_curso_ano(Nobase *alunos,
                                              int cod_curso,
                                              int ano_ingresso) {
    if (alunos != NULL) {

        imprimir_matricula_nome_alunos_curso_ano(alunos->esq,
                                                 cod_curso,
                                                 ano_ingresso);

        if (alunos->info1.info_aluno.cod_curso == cod_curso &&
            alunos->info1.info_aluno.ano_ingresso == ano_ingresso) {

            printf("Matricula : %d\n",
                   alunos->info1.info_aluno.matricula);

            printf("Nome : %s\n",
                   alunos->info1.info_aluno.nome);
        }

        imprimir_matricula_nome_alunos_curso_ano(alunos->cen,
                                                 cod_curso,
                                                 ano_ingresso);

        if (alunos->num_infos == 2) {

            if (alunos->info2.info_aluno.cod_curso == cod_curso &&
                alunos->info2.info_aluno.ano_ingresso == ano_ingresso) {

                printf("Matricula : %d\n",
                       alunos->info2.info_aluno.matricula);

                printf("Nome : %s\n",
                       alunos->info2.info_aluno.nome);
            }

            imprimir_matricula_nome_alunos_curso_ano(alunos->dir,
                                                     cod_curso,
                                                     ano_ingresso);
        }
    }
}

// ------------------------------------------------------------------------------------
//Questão 3

/*
    (3) Mostrar quantos alunos tem um determinado curso.
*/

void cont_alunos(Nobase *alunos,
                 int cod_curso,
                 int *quant) {

    if (alunos != NULL) {

        cont_alunos(
            alunos->esq,
            cod_curso,
            quant
        );

        if (alunos->info1.info_aluno.cod_curso ==
            cod_curso) {

            printf(
                "Matricula : %d\n",
                alunos->info1.info_aluno.matricula
            );

            printf(
                "Nome : %s\n",
                alunos->info1.info_aluno.nome
            );

            *quant += 1;
        }

        cont_alunos(
            alunos->cen,
            cod_curso,
            quant
        );

        if (alunos->num_infos == 2) {

            if (alunos->info2.info_aluno.cod_curso ==
                cod_curso) {

                printf(
                    "Matricula : %d\n",
                    alunos->info2.info_aluno.matricula
                );

                printf(
                    "Nome : %s\n",
                    alunos->info2.info_aluno.nome
                );

                *quant += 1;
            }

            cont_alunos(
                alunos->dir,
                cod_curso,
                quant
            );
        }
    }
}

void quante_alunos_curso(Nobase *alunos,
                         int cod_curso) {

    int quant_alunos = 0;

    if (alunos != NULL) {

        cont_alunos(
            alunos,
            cod_curso,
            &quant_alunos
        );

        printf(
            "O curso com o codigo : %d possui %d aluno(s)\n",
            cod_curso,
            quant_alunos
        );
    }
}

// ------------------------------------------------------------------------------------

//Questao 4
//---------------------------------------------------------------------
/*
    (4) Imprimir a árvore de cursos em ordem crescente pelo código do curso.
*/

void imprimir_curso_info(Dado info) {
    printf("\nCodigo do curso : %d\n",
           info.info_curso.cod_curso);

    printf("Nome do curso : %s\n",
           info.info_curso.nome_curso);

    printf("Quantidade de blocos do curso : %d\n",
           info.info_curso.quant_blocos);

    printf("Numero de semanas do curso : %d\n",
           info.info_curso.num_semanas);

    if (info.info_curso.endereço_disciplina != NULL) {
        printf("Disciplinas do curso : \n");

        imprimir_disciplinas_cresente(
            info.info_curso.endereço_disciplina
        );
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

//Questao 5
//---------------------------------------------------------------------
/*
    Busca um curso pelo código na árvore 2-3.
*/
Nobase *busca(Nobase *no, int cod) {

    Nobase *achou = NULL;

    if (no != NULL) {

        if (no->info1.info_curso.cod_curso == cod) {

            achou = no;
        }
        else if (no->num_infos == 2 &&
                 no->info2.info_curso.cod_curso == cod) {

            achou = no;
        }
        else if (cod < no->info1.info_curso.cod_curso) {

            achou = busca(
                no->esq,
                cod
            );
        }
        else if (no->num_infos == 1 ||
                 cod < no->info2.info_curso.cod_curso) {

            achou = busca(
                no->cen,
                cod
            );
        }
        else {

            achou = busca(
                no->dir,
                cod
            );
        }
    }

    return achou;
}

/*
    (5) Imprimir os dados de um curso dado o código do mesmo.
*/
void imprimir_curso_codigo(Nobase *cursos,
                           int cod_curso) {

    if (cursos != NULL) {

        Nobase *curso_achou;

        curso_achou = busca(
            cursos,
            cod_curso
        );

        if (curso_achou != NULL) {

            if (curso_achou->info1.info_curso.cod_curso ==
                cod_curso) {

                imprimir_curso_info(
                    curso_achou->info1
                );
            }
            else if (
                curso_achou->num_infos == 2 &&
                curso_achou->info2.info_curso.cod_curso ==
                cod_curso
            ) {

                imprimir_curso_info(
                    curso_achou->info2
                );
            }
        }
    }
}

//----------------------------------------------------------------------
//Questão 6
//---------------------------------------------------------------------
/*
    (6) Imprimir todos os cursos com a mesma quantidade de blocos,
    onde o usuário informa a quantidade de blocos.
*/
void imprimir_curso_iguais_quant_blocos(Nobase *cursos,
                                        int quant_blocos) {

    if (cursos != NULL) {

        imprimir_curso_iguais_quant_blocos(cursos->esq,
                                           quant_blocos);

        if (cursos->info1.info_curso.quant_blocos ==
            quant_blocos) {

            imprimir_curso_info(cursos->info1);
        }

        imprimir_curso_iguais_quant_blocos(cursos->cen,
                                           quant_blocos);

        if (cursos->num_infos == 2) {

            if (cursos->info2.info_curso.quant_blocos ==
                quant_blocos) {

                imprimir_curso_info(cursos->info2);
            }

            imprimir_curso_iguais_quant_blocos(cursos->dir,
                                               quant_blocos);
        }
    }
}

//----------------------------------------------------------------------
//Questão 7
//---------------------------------------------------------------------

/*
    (7) Imprimir a árvore de disciplinas em ordem crescente
    pelo código das disciplinas dado o código do curso.
*/

void imprimir_disciplinas_cresente(Nobase *disciplinas) {

    if (disciplinas != NULL) {

        imprimir_disciplinas_cresente(
            disciplinas->esq
        );

        imprimir_disciplina_info(
            disciplinas->info1
        );

        imprimir_disciplinas_cresente(
            disciplinas->cen
        );

        if (disciplinas->num_infos == 2) {

            imprimir_disciplina_info(
                disciplinas->info2
            );

            imprimir_disciplinas_cresente(
                disciplinas->dir
            );
        }
    }
}

void imprimir_disciplinas_do_curso(Nobase *cursos,
                                   int cod_curso) {

    if (cursos != NULL) {

        Nobase *curso_achou;

        curso_achou = busca(
            cursos,
            cod_curso
        );

        if (curso_achou != NULL) {

            if (curso_achou->info1.info_curso.cod_curso ==
                cod_curso) {

                imprimir_disciplinas_cresente(
                    curso_achou
                    ->info1
                    .info_curso
                    .endereço_disciplina
                );
            }
            else if (
                curso_achou->num_infos == 2 &&
                curso_achou->info2.info_curso.cod_curso ==
                cod_curso
            ) {

                imprimir_disciplinas_cresente(
                    curso_achou
                    ->info2
                    .info_curso
                    .endereço_disciplina
                );
            }
        }
    }
}

//----------------------------------------------------------------------
/*
    Imprime os dados de uma disciplina armazenada em um Dado.
*/
void imprimir_disciplina_info(Dado info) {
    printf("Codigo da disciplina : %d\n",
           info.info_disciplina.cod_disciplinas);

    printf("Nome da disciplina : %s\n",
           info.info_disciplina.nome_disciplina);

    printf("Bloco da disciplina : %d\n",
           info.info_disciplina.bloco);

    printf("Carga horaria da disciplina : %d\n",
           info.info_disciplina.carga_horaria);
}

/*
    (8) Imprimir os dados de uma disciplina dado o código dela
    e o código do curso ao qual ela pertence.
*/
void imprimir_disciplina_do_curso(Nobase *cursos,
                                  int cod_curso,
                                  int cod_disciplina) {
    if (cursos != NULL) {
        Nobase *curso_achou = busca(cursos, cod_curso);

        if (curso_achou != NULL) {
            Nobase *arvore_disciplinas = NULL;

            if (curso_achou->info1.info_curso.cod_curso == cod_curso) {
                arvore_disciplinas =
                    curso_achou->info1.info_curso.endereço_disciplina;
            } else if (curso_achou->num_infos == 2 &&
                       curso_achou->info2.info_curso.cod_curso == cod_curso) {
                arvore_disciplinas =
                    curso_achou->info2.info_curso.endereço_disciplina;
            }

            if (arvore_disciplinas != NULL) {
                Nobase *disciplina_achou = busca(arvore_disciplinas,
                                                 cod_disciplina);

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
//Questão 9
//---------------------------------------------------------------------
/*
    (9) Imprimir as disciplinas de um determinado bloco de um curso,
    dado o bloco e o código do curso.
*/

void imprimir_disciplinas_bloco(Nobase *disciplinas,
                                int bloco) {
    if (disciplinas != NULL) {

        imprimir_disciplinas_bloco(disciplinas->esq,
                                   bloco);

        if (disciplinas->info1.info_disciplina.bloco == bloco) {
            imprimir_disciplina_info(disciplinas->info1);
        }

        imprimir_disciplinas_bloco(disciplinas->cen,
                                   bloco);

        if (disciplinas->num_infos == 2) {

            if (disciplinas->info2.info_disciplina.bloco == bloco) {
                imprimir_disciplina_info(disciplinas->info2);
            }

            imprimir_disciplinas_bloco(disciplinas->dir,
                                       bloco);
        }
    }
}

void imprimir_disciplinas_bloco_curso(Nobase *cursos,
                                      int cod_curso,
                                      int num_bloco) {
    if (cursos != NULL) {

        Nobase *curso_achou = busca(cursos,
                                    cod_curso);

        if (curso_achou != NULL) {

            Nobase *arvore_disciplinas = NULL;

            if (curso_achou->info1.info_curso.cod_curso == cod_curso) {
                arvore_disciplinas =
                    curso_achou->info1.info_curso.endereço_disciplina;
            } else if (curso_achou->num_infos == 2 &&
                       curso_achou->info2.info_curso.cod_curso == cod_curso) {
                arvore_disciplinas =
                    curso_achou->info2.info_curso.endereço_disciplina;
            }

            if (arvore_disciplinas != NULL) {
                imprimir_disciplinas_bloco(arvore_disciplinas,
                                           num_bloco);
            }
        }
    }
}

//----------------------------------------------------------------------
//Questão 10
//---------------------------------------------------------------------
/*
    (10) Imprimir todas as disciplinas de um determinado curso
    com a mesma carga horária.
*/

void imprimir_disciplinas_carga_horaria(Nobase *disciplinas,
                                        int carga_horaria) {
    if (disciplinas != NULL) {

        imprimir_disciplinas_carga_horaria(disciplinas->esq,
                                           carga_horaria);

        if (disciplinas->info1.info_disciplina.carga_horaria ==
            carga_horaria) {

            imprimir_disciplina_info(disciplinas->info1);
        }

        imprimir_disciplinas_carga_horaria(disciplinas->cen,
                                           carga_horaria);

        if (disciplinas->num_infos == 2) {

            if (disciplinas->info2.info_disciplina.carga_horaria ==
                carga_horaria) {

                imprimir_disciplina_info(disciplinas->info2);
            }

            imprimir_disciplinas_carga_horaria(disciplinas->dir,
                                               carga_horaria);
        }
    }
}

void imprimir_disciplinas_curso_carga_horaria(Nobase *cursos,
                                              int cod_curso,
                                              int carga_horaria) {
    if (cursos != NULL) {

        Nobase *curso_achou = busca(cursos,
                                    cod_curso);

        if (curso_achou != NULL) {

            Nobase *arvore_disciplinas = NULL;

            if (curso_achou->info1.info_curso.cod_curso == cod_curso) {
                arvore_disciplinas =
                    curso_achou->info1.info_curso.endereço_disciplina;
            } else if (curso_achou->num_infos == 2 &&
                       curso_achou->info2.info_curso.cod_curso == cod_curso) {
                arvore_disciplinas =
                    curso_achou->info2.info_curso.endereço_disciplina;
            }

            if (arvore_disciplinas != NULL) {
                imprimir_disciplinas_carga_horaria(arvore_disciplinas,
                                                   carga_horaria);
            }
        }
    }
}