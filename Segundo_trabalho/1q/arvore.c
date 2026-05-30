#include "arvore.h"
#include <stdio.h>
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

// --------------------------------------------------------------------------------------
// funções base para todas as arvores

int remover_no(Nobase **no, int chave) {

  int sucesso = 0;
  if (busca((*no), chave) != NULL) {

    sucesso = remover_no_auxiliar(no, chave);

    if (sucesso == 1 && (*no) != NULL) {

      (*no)->cor = Preto;
    }
  }

  return sucesso;
}
int remover_no_auxiliar(Nobase **no, int chave) {
  int sucesso = 0;

  if ((*no) != NULL) {

    if (busca((*no), chave) != NULL) {

      if (chave < (delvolver_chave((*no)))) {

        if (cor((*no)->esq) == Preto && cor((*no)->esq->esq) == Preto) {

          mover_vermelho_esquerda(no);
        }

        sucesso = remover_no_auxiliar(&(*no)->esq, chave);
      } else {

        if (cor((*no)->esq) == Vermelho) {
          rotacionar_dir(no);
        }
        if (chave == delvolver_chave((*no)) && (*no)->dir == NULL) {
          Nobase *auxi = (*no);
          (*no) = NULL;
          free(auxi);
        } else {
          if (cor((*no)->dir) == Preto && cor((*no)->dir->esq) == Preto) {

            mover_vermelho_direita(no);
          }

          if (chave == delvolver_chave((*no))) {
            Nobase *menor = buscar_menor((*no)->dir);
            (*no)->dado = menor->dado;
            remover_menor(&(*no)->dir);

          } else {
            sucesso = remover_no_auxiliar(&(*no)->dir, chave);
          }
        }
      }
      if ((*no) != NULL) {
        balancear(no);
      }

      sucesso = 1;
    }
  }

  return sucesso;
}

int delvolver_chave(Nobase *no) {
  int chave;
  if (no->tipo == ALUNO) {
    chave = no->dado.info_aluno.matricula;

  } else if (no->tipo == CURSO) {
    chave = no->dado.info_curso.cod_curso;

  } else {
    chave = no->dado.info_disciplina.cod_disciplinas;
  }

  return chave;
}

void balancear(Nobase **no) {
  if (*no != NULL) {

    if (cor((*no)->dir) == Vermelho) {
      rotacionar_esq(no);
    }
    if (cor((*no)->esq) == Vermelho && cor((*no)->esq->esq) == Vermelho) {
      rotacionar_dir(no);
    }
    if (cor((*no)->dir) == Vermelho && cor((*no)->esq) == Vermelho) {
      troca_cor(no);
    }
  }
}

Nobase *busca(Nobase *no, int cod) {
  Nobase *achou = NULL;

  if (no != NULL) {
    if (delvolver_chave(no) == cod) {

      achou = no;

    } else if (cod < delvolver_chave(no)) {

      achou = busca(no->esq, cod);
    } else {
      achou = busca(no->dir, cod);
    }
  }
  return achou;
}

Nobase *buscar_menor(Nobase *no) {

  Nobase *menor = no;
  if (no != NULL) {

    while (menor->esq != NULL) {

      menor = menor->esq;
    }
  }

  return menor;
}

void remover_menor(Nobase **no) {

  if (*no != NULL) {
    if ((*no)->esq == NULL) {
      Nobase *auxi = (*no);
      (*no) = NULL;
      free(auxi);

    } else {
      if (cor((*no)->esq) == Preto && cor((*no)->esq->esq) == Preto) {
        mover_vermelho_esquerda(no);
      }

      remover_menor(&(*no)->esq);
      balancear(no);
    }
  }
}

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

void mover_vermelho_esquerda(Nobase **no) {

  troca_cor(no);

  if (cor((*no)->dir->esq) == Vermelho) {

    rotacionar_dir(&(*no)->dir);
    rotacionar_esq(no);
    troca_cor(no);
  }
}
void mover_vermelho_direita(Nobase **no) {

  troca_cor(no);

  if (cor((*no)->esq->esq) == Vermelho) {

    rotacionar_dir(no);
    troca_cor(no);
  }
}

void troca_cor(Nobase **r) {
  if (*r != NULL) {
    if (cor((*r)) == Vermelho) {
      (*r)->cor = Preto;
    } else {
      (*r)->cor = Vermelho;
    }

    if ((*r)->esq != NULL) {
      if (cor((*r)->esq) == Vermelho) {
        (*r)->esq->cor = Preto;
      } else {
        (*r)->esq->cor = Vermelho;
      }
    }

    if ((*r)->dir != NULL) {
      if (cor((*r)->dir) == Vermelho) {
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
      while (busca(aluno, mat) != NULL) {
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

      while ((busca(curso, cod)) == NULL) {
        printf("Curso não encontrado, Digite o codigo do seu curso novamente:");
        scanf("%d", &cod);
      }

      int ano;
      printf("Digite o ano ingresante: ");
      scanf("%d", &ano);
      while (ano > 2026) {
        printf(" Ano invalido, Digite o ano ingresante novamente: ");
        scanf("%d", &ano);
      }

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
  } else if (delvolver_chave(novo) < delvolver_chave((*r))) {

    sucesso = inserir_no(&((*r)->esq), novo);
  } else {
    sucesso = inserir_no(&((*r)->dir), novo);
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

  Nobase *novo = (Nobase *)malloc(sizeof(Nobase));
  if (novo != NULL) {
    int cod;
    printf("Digite o codigo do curso :");
    scanf("%d", &cod);
    while (busca(cursos, cod) != NULL) {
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

    while (((semanas != 15) && (semanas != 18) && (semanas != 20))) {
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

// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// todas as funções auxiliares de disciplinas

int ler_dados_disciplinas(Nobase *curso) {
  int sucesso = 0;

  if (curso != NULL) {

    int cod_curso;
    printf("Digite o codigo do curso dessa disciplina : ");
    scanf("%d", &cod_curso);
    while (busca(curso, cod_curso) == NULL) {
      printf("codigo invalido, digite o codigo de um curso valido : ");
      scanf("%d", &cod_curso);
    }
    Nobase *curso_encontrado = busca(curso, cod_curso);
    Nobase *novo = (Nobase *)malloc(sizeof(Nobase));

    if (novo != NULL) {
      int cod;
      printf("Digite o codigo da disciplina :");
      scanf("%d", &cod);
      while (busca(curso_encontrado->dado.info_curso.endereço_disciplina,
                   cod) != NULL) {
        printf(" o codigo da disciplina ja existe, tente novamente :");
        scanf("%d", &cod);
      }
      char nome[MAX_NOME];
      printf("Digite o nome da disciplina :");
      scanf(" %99[^\n]", nome);
      getchar(); // limpa o buffer

      int bloco;
      printf("Digite o bloco da disciplina: menor que %d ",
             curso_encontrado->dado.info_curso.quant_blocos);
      scanf("%d", &bloco);
      while (bloco > curso_encontrado->dado.info_curso.quant_blocos) {
        printf(" numero do bloco invalido, tente novamente:");
        scanf("%d", &bloco);
      }

      int carga;
      printf("Digite a carga horaria: ");
      scanf("%d", &carga);
      while (carga % curso_encontrado->dado.info_curso.num_semanas != 0) {
        printf("carga horaria invalida, Digite a carga horaria que seja um "
               "numero múltipla do número de semanas do curso que é %d : ",
               curso_encontrado->dado.info_curso.num_semanas);
        scanf("%d", &carga);
      }

      novo->dado.info_disciplina.cod_disciplinas = cod;
      strcpy(novo->dado.info_disciplina.nome_disciplina, nome);
      novo->dado.info_disciplina.bloco = bloco;
      novo->dado.info_disciplina.carga_horaria = carga;
      novo->cor = Vermelho;
      novo->tipo = DISCIPLINA;
      novo->esq = NULL;
      novo->dir = NULL;

      sucesso = inserir(
          (&curso_encontrado->dado.info_curso.endereço_disciplina), novo);
    }
  }
  return sucesso;
}

// ------------------------------------------------------------------------------------
// funções de imprimir
// (1) Imprimir matricula e nome dos alunos de um determinado curso, no qual o
// usuário informe o código do curso;

void imprimir_matricula_nome_alunos(Nobase *alunos, int cod_curso) {

  if (alunos != NULL) {

    imprimir_matricula_nome_alunos(alunos->esq, cod_curso);
    if (alunos->dado.info_aluno.cod_curso == cod_curso) {
      printf("Matriculo : %d \n", alunos->dado.info_aluno.matricula);
      printf("Nome : %s \n", alunos->dado.info_aluno.nome);
    }

    imprimir_matricula_nome_alunos(alunos->dir, cod_curso);
  }
}

// ------------------------------------------------------------------------------------

// (2) Imprimir matricula e nome dos alunos de um determinado curso que entraram
// em um determinado ano, no qual o usuário informe o código do curso e o ano de
// ingresso;
void imprimir_matricula_nome_alunos_curso_ano(Nobase *alunos, int cod_curso,
                                              int ano_ingresso) {

  if (alunos != NULL) {

    imprimir_matricula_nome_alunos_curso_ano(alunos->esq, cod_curso,ano_ingresso);
    if ((alunos->dado.info_aluno.cod_curso == cod_curso) &&
        (alunos->dado.info_aluno.ano_ingresso == ano_ingresso)) {
      printf("Matriculo : %d \n", alunos->dado.info_aluno.matricula);
      printf("Nome : %s \n", alunos->dado.info_aluno.nome);
    }

   imprimir_matricula_nome_alunos_curso_ano(alunos->dir, cod_curso,ano_ingresso);
  }
}

// ------------------------------------------------------------------------------------
// (3) Mostrar quantos alunos tem um determinado curso.

void cont_alunos(Nobase *alunos, int cod_curso, int *quant) {

  if (alunos != NULL) {

    cont_alunos(alunos->esq, cod_curso, quant);
    if (alunos->dado.info_aluno.cod_curso == cod_curso) {
      printf("Matriculo : %d \n", alunos->dado.info_aluno.matricula);
      printf("Nome : %s \n", alunos->dado.info_aluno.nome);
      *quant += 1;
    }
    cont_alunos(alunos->dir, cod_curso, quant);
  }
}

void quante_alunos_curso(Nobase *alunos, int cod_curso) {

  int quant_alunos = 0;

  if (alunos != NULL) {
    cont_alunos(alunos, cod_curso, &quant_alunos);

    printf("O curso com o codigo : %d, possui %d Aluno \n", cod_curso,
           quant_alunos);
  }
}

// ------------------------------------------------------------------------------------
// (4) Imprimir a árvore de cursos em ordem crescente pelo código do curso;
void imprimir_curso(Nobase *curso) {

  if (curso != NULL) {

    printf("Codigo do curso : %d", curso->dado.info_curso.cod_curso);
    printf("Nome do curso : %s", curso->dado.info_curso.nome_curso);
    printf("Quantidade de blocos do curso : %d",
           curso->dado.info_curso.quant_blocos);
    printf("Numero de semanas do curso : %d",
           curso->dado.info_curso.num_semanas);

    if (curso->dado.info_curso.endereço_disciplina != NULL) {

      printf("Disciplinas do curso : \n");
      imprimir_disciplinas_cresente(curso->dado.info_curso.endereço_disciplina);
    }
  }
}
void imprimir_cursos_cresente(Nobase *cursos) {

  if (cursos != NULL) {

    imprimir_cursos_cresente(cursos->esq);
    imprimir_curso(cursos);
    imprimir_cursos_cresente(cursos->dir);
  }
}

// ------------------------------------------------------------------------------------
// (5) Imprimir os dados de um curso dado o código do mesmo;
void imprimir_curso_codigo(Nobase *cursos, int cod_curso) {

  if (cursos != NULL) {

    Nobase *curso_achou = busca(cursos, cod_curso);
    if (curso_achou != NULL) {

      imprimir_curso(curso_achou);
    }
  }
}

// ------------------------------------------------------------------------------------
// (6) Imprimir todos os cursos com a mesma quantidade de blocos, onde o usuário
// informe a quantidade de blocos;

void imprimir_curso_iguais_quant_blocos(Nobase *cursos, int quant_blocos) {

  if (cursos != NULL) {
    imprimir_curso_iguais_quant_blocos(cursos->esq, quant_blocos);

    if (cursos->dado.info_curso.quant_blocos == quant_blocos) {
      imprimir_curso(cursos);
    }

    imprimir_curso_iguais_quant_blocos(cursos->dir, quant_blocos);
  }
}

// ----------------------------------------------------------------------------------
// (7) Imprimir a árvore de disciplinas em ordem
// crescente pelo código das disciplinas dado o código do curso;

void imprimir_disciplinas_cresente(Nobase *disciplinas) {

  if (disciplinas != NULL) {

    imprimir_disciplinas_cresente(disciplinas->esq);
    imprimir_disciplina(disciplinas);
    imprimir_disciplinas_cresente(disciplinas->dir);
  }
}

void imprimir_disciplinas_do_curso(Nobase *cursos, int cod_curso) {

  if (cursos != NULL) {

    Nobase *curso_achou = busca(cursos, cod_curso);
    if (curso_achou != NULL) {
      imprimir_disciplinas_cresente(
          curso_achou->dado.info_curso.endereço_disciplina);
    }
  }
}
// ----------------------------------------------------------------------------------
//(8) Imprimir os dados de uma disciplina dado o código dela e do curso ao qual
// ela pertence;

void imprimir_disciplina(Nobase *disciplinas) {

  if (disciplinas != NULL) {
    printf("Codigo da disciplina : %d",
           disciplinas->dado.info_disciplina.cod_disciplinas);
    printf("Nome da disciplina : %s",
           disciplinas->dado.info_disciplina.nome_disciplina);
    printf("Bloco da disciplina: %d", disciplinas->dado.info_disciplina.bloco);
    printf("Carga horaria da disciplina : %d",
           disciplinas->dado.info_disciplina.carga_horaria);
  }
}

void imprimir_disciplina_do_curso(Nobase *cursos, int cod_curso,
                                  int cod_disciplina) {

  if (cursos != NULL) {

    Nobase *curso_achou = busca(cursos, cod_curso);
    if (curso_achou != NULL) {

      Nobase *disciplina_achou = busca(
          curso_achou->dado.info_curso.endereço_disciplina, cod_disciplina);

      if (disciplina_achou != NULL) {
        imprimir_disciplina(disciplina_achou);
      }
    }
  }
}

// ----------------------------------------------------------------------------------
// (9) Imprimir as disciplinas de um determinado bloco de um curso, dado o bloco
// e o código do curso;
void imprimir_disciplinas_bloco(Nobase *disciplinas, int bloco) {

  if (disciplinas != NULL) {
    imprimir_disciplinas_bloco(disciplinas->esq, bloco);
    if (disciplinas->dado.info_disciplina.bloco == bloco) {
      imprimir_disciplina(disciplinas);
    }
    imprimir_disciplinas_bloco(disciplinas->dir, bloco);
  }
}
void imprimir_disciplinas_bloco_curso(Nobase *cursos, int cod_curso,
                                      int num_bloco) {

  if (cursos != NULL) {

    Nobase *curso_achou = busca(cursos, cod_curso);

    if (curso_achou != NULL) {

      imprimir_disciplinas_bloco(
          curso_achou->dado.info_curso.endereço_disciplina, num_bloco);
    }
  }
}

// ----------------------------------------------------------------------------------
//(10)Imprimir todas as disciplinas de um determinado
// curso com a mesma carga horária, onde o código do curso e a carga horária
// devem ser informadas pelo usuário;

void imprimir_disciplinas_carga_horaria(Nobase *disciplinas,
                                        int carga_horaria) {

  if (disciplinas != NULL) {
    imprimir_disciplinas_carga_horaria(disciplinas->esq, carga_horaria);
    if (disciplinas->dado.info_disciplina.carga_horaria == carga_horaria) {

      imprimir_disciplina(disciplinas);
    }
    imprimir_disciplinas_carga_horaria(disciplinas->dir, carga_horaria);
  }
}

void imprimir_disciplinas_curso_carga_horaria(Nobase *cursos, int cod_curso,
                                              int carga_horaria) {

  if (cursos != NULL) {

    Nobase *curso_achou = busca(cursos, cod_curso);

    if (curso_achou != NULL) {

      imprimir_disciplinas_carga_horaria(
          curso_achou->dado.info_curso.endereço_disciplina, carga_horaria);
    }
  }
}

// ----------------------------------------------------------------------------------
//(11)Excluir uma disciplina dado o código
// da disciplina e o código do curso;

int remover_disciplina_curso(Nobase **cursos, int cod_curso,
                             int cod_disciplina) {
  int sucesso = 0;

  if ((*cursos) != NULL) {

    Nobase *curso_achou = busca((*cursos), cod_curso);

    if (curso_achou != NULL) {

      sucesso = remover_no(&(curso_achou->dado.info_curso.endereço_disciplina),
                           cod_disciplina);
    }
  }

  return sucesso;
}

// ----------------------------------------------------------------------------------
//(12)Excluir um curso dado o código do
// mesmo, desde que não tenha nenhuma disciplina cadastrada para aquele curso.
int remover_curso_sem_disciplinas(Nobase **cursos, int cod_curso) {
  int sucesso = 0;

  if (*cursos != NULL) {

    Nobase *curso_achou = busca(*cursos, cod_curso);

    if (curso_achou != NULL) {

      if (curso_achou->dado.info_curso.endereço_disciplina == NULL) {

        sucesso = remover_no(cursos, cod_curso);
      }
    }
  }

  return sucesso;
}