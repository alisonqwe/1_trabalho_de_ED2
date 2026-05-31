#include "arv23.h"

#include <stdio.h>
#include <stdlib.h>

// ═══════════════════════════════════════════════════════════════
// Funções base da árvore 2-3
// ═══════════════════════════════════════════════════════════════

int buscar_chave_tipo(Dado info, Tipo_dado tipo) {
  int chave;
  // Se o tipo mapeado no nó for um Aluno, a chave é a matrícula
  if (tipo == ALUNO)
    chave = info.info_aluno.matricula;
  // Se o tipo mapeado no nó for um Curso, a chave é o código do curso
  if (tipo == CURSO)
    chave = info.info_curso.cod_curso;
  // Se for uma Disciplina, a chave é o código da disciplina
  if (tipo == DISCIPLINA)
    chave = info.info_disciplina.cod_disciplinas;

  return chave;
}

// Versão exigida pelo .h que retorna por padrão a matrícula do aluno
int buscar_chave(Dado info) { return info.info_aluno.matricula; }

int ehfolha(Nobase *no) {
  int folha = 0;
  if (no != NULL) {
    // Um nó é folha se todos os seus ponteiros para filhos forem nulos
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
    // O menor elemento sempre estará no extremo esquerdo inferior
    while (menor->esq != NULL)
      menor = menor->esq;
  }

  return menor;
}

Dado *buscar_conteudo(Nobase *subArvore, int chave) {
  Dado *conteudo = NULL;

  if (subArvore != NULL) {
    // Busca o identificador numérico da primeira informação do nó
    int chave1 = buscar_chave_tipo(subArvore->info1, subArvore->tipo);

    // Se a chave for igual à primeira informação, encontramos o elemento
    if (chave == chave1)
      conteudo = &subArvore->info1;
    // Se o nó tiver 2 infos e for igual à segunda informação, encontramos o elemento
    if (subArvore->num_infos == 2 &&
        chave == buscar_chave_tipo(subArvore->info2, subArvore->tipo))
      conteudo = &subArvore->info2;
    // Se a chave for menor que a chave1, desce para a subárvore esquerda
    if (chave < chave1)
      return buscar_conteudo(subArvore->esq, chave);
    // Se o nó tiver 1 info ou for menor que a chave2, desce pelo centro
    if (subArvore->num_infos == 1 ||
        chave < buscar_chave_tipo(subArvore->info2, subArvore->tipo))
      conteudo = buscar_conteudo(subArvore->cen, chave);
    // Caso contrário, desce pela subárvore direita
    conteudo = buscar_conteudo(subArvore->dir, chave);
  }

  return conteudo;
}

Nobase *criar_no(Dado info, Nobase *filho_esquerdo, Nobase *filho_centro) {
  // Aloca memória para o novo nó do sistema
  Nobase *novo = (Nobase *)malloc(sizeof(Nobase));
  if (novo) {
    novo->info1 = info; // Configura o primeiro dado enviado
    novo->num_infos = 1; // Todo nó novo inicia com apenas 1 informação
    novo->esq = filho_esquerdo; // Associa o ponteiro do filho esquerdo
    novo->cen = filho_centro; // Associa o ponteiro do filho central
    novo->dir = NULL; // Filho direito inicia vazio
  }
  return novo;
}

void adicionar_infor(Nobase **atual, Dado info, Nobase *filho) {
  // Pega as chaves para fazer a comparação de ordenação
  int chave_nova = buscar_chave_tipo(info, (*atual)->tipo);
  int chave1 = buscar_chave_tipo((*atual)->info1, (*atual)->tipo);

  // Se a chave nova for maior que a info1, ela vira a info2 à direita
  if (chave_nova > chave1) {
    (*atual)->info2 = info;
    (*atual)->dir = filho;
  } else {
    // Caso contrário, empurra a info1 para a info2 e coloca o novo dado na info1
    (*atual)->info2 = (*atual)->info1;
    (*atual)->info1 = info;
    (*atual)->dir = (*atual)->cen;
    (*atual)->cen = filho;
  }
  (*atual)->num_infos = 2; // Atualiza o nó para indicar que agora tem 2 dados
}

Nobase *quebra_no(Nobase **no, Dado info, Dado *sobe, Nobase *filho) {
  Nobase *maior;
  int chave = buscar_chave_tipo(info, (*no)->tipo);
  int chave1 = buscar_chave_tipo((*no)->info1, (*no)->tipo);
  int chave2 = buscar_chave_tipo((*no)->info2, (*no)->tipo);

  // Caso 1: O elemento novo é o maior de todos os três
  if (chave > chave2) {
    *sobe = (*no)->info2; // O do meio (antigo info2) sobe pro pai
    maior = criar_no(info, (*no)->dir, filho); // Cria o novo nó com a info nova
  } 
  // Caso 2: O elemento novo é o valor do meio (mediana)
  else if (chave > chave1) {
    *sobe = info; // A info nova é quem sobe para o pai
    maior = criar_no((*no)->info2, filho, (*no)->dir); // Cria o novo nó com a antiga info2
  } 
  // Caso 3: O elemento novo é o menor de todos
  else {
    *sobe = (*no)->info1; // O do meio (antigo info1) sobe pro pai
    (*no)->info1 = info; // O nó atual assume a info nova que é menor
    maior = criar_no((*no)->info2, (*no)->cen, (*no)->dir); // Cria o novo nó com a antiga info2
  }
  (*no)->num_infos = 1; // O nó original agora passa a ter apenas 1 informação
  (*no)->dir = NULL; // Limpa o ponteiro direito do nó original
  return maior; // Retorna a nova metade criada à direita
}

Nobase *inserir_no(Nobase *pai, Nobase **subArvore, Dado info, Dado *sobe,
                   int *resp) {
  Nobase *maior = NULL;

  // Se a árvore estiver vazia, cria a raiz inicial
  if (*subArvore == NULL) {
    *subArvore = criar_no(info, NULL, NULL);
    *resp = 1;
  } else {
    int chave = buscar_chave_tipo(info, (*subArvore)->tipo);
    int chave1 = buscar_chave_tipo((*subArvore)->info1, (*subArvore)->tipo);

    // Se chegamos no nível folha, realizamos a tentativa de inserção
    if (ehfolha(*subArvore)) {
      // Se tiver espaço livre (1 info), adiciona direto no nó
      if ((*subArvore)->num_infos == 1) {
        adicionar_infor(subArvore, info, NULL);
        *resp = 1;
      } else {
        // Se estiver cheio (2 infos), divide o nó (split)
        maior = quebra_no(subArvore, info, sobe, NULL);
        // Se for a própria raiz estourando (sem pai), cria um novo nível acima
        if (pai == NULL) {
          *subArvore = criar_no(*sobe, *subArvore, maior);
          maior = NULL;
          *resp = 1;
        }
      }
    } else {
      // Caso não seja folha, navega recursivamente para os filhos abaixo
      if (chave < chave1)
        maior = inserir_no(*subArvore, &(*subArvore)->esq, info, sobe, resp);
      else if ((*subArvore)->num_infos == 1 ||
               chave < buscar_chave_tipo((*subArvore)->info2, (*subArvore)->tipo))
        maior = inserir_no(*subArvore, &(*subArvore)->cen, info, sobe, resp);
      else
        maior = inserir_no(*subArvore, &(*subArvore)->dir, info, sobe, resp);

      // Trata o retorno da recursão caso algum nó filho tenha sofrido quebra
      if (maior != NULL) {
        // Se o nó atual tiver espaço, aceita o elemento que subiu
        if ((*subArvore)->num_infos == 1) {
          adicionar_infor(subArvore, *sobe, maior);
          *resp = 1;
          maior = NULL; // Quebra resolvida
        } else {
          // Se o nó atual também estiver cheio, quebra ele também e propaga para cima
          maior = quebra_no(subArvore, *sobe, sobe, maior);
          // Se o estouro atingiu o topo do programa, cria uma nova raiz principal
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