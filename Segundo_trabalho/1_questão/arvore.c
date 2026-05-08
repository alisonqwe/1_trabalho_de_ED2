#include "arvore.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_NOME 100



union dado{





} ;

struct infaluno{
  int matricula;
  char nome [MAX_NOME];
  int cod_curso;
  int ano_ingresso;
  int semestre_ingresso;


};

struct infcurso{

   int cod_curso;
  char nome_curso[MAX_NOME];
  int quant_blocos;
  int num_semanas;
  Disciplina *endereço_disciplina;



};
struct infdicipina{

  int cod_disciplinas;
  char nome_disciplina[MAX_NOME];
  int bloco;
  int carga_horaria;


};




struct aluno {

  InfAluno info;
  Aluno *esq;
  Aluno *dir;
  int cor;
  //   0 =preto
  //   1 = vermelho
};
struct curso {

  INfCurso info;
  Curso *esq;
  Curso *dir;
  int cor;
  //   0 =preto
  //   1 = vermelho
};

struct dicipina {

  INfDisciplina info;
  Disciplina *esq;
  Disciplina *dir;
  int cor;
  //   0 =preto
  //   1 = vermelho
};

// --------------------------------------------------------------------------------------
void rotacionar_esq_aluno(Aluno **r){
    Aluno *auxi =(*r)->dir;
    (*r)->dir = auxi->esq;
    auxi->esq = (*r);
    auxi->cor=(*r)->cor;
    (*r)->cor = 1;
    (*r) = auxi;
    
}

void rotacionar_dir_aluno(Aluno **r){
     Aluno *auxi =(*r)->esq;
    (*r)->esq = auxi->dir;
    auxi->dir = (*r);
    auxi->cor=(*r)->cor;
    (*r)->cor = 1;
    (*r) = auxi;
}

void troca_cor_aluno(Aluno **r) {
    if (*r != NULL) {
        (*r)->cor = !cor_aluno(*r);

        if ((*r)->esq != NULL) {
            (*r)->esq->cor = !cor_aluno((*r)->esq);
        }

        if ((*r)->dir != NULL) {
            (*r)->dir->cor = !cor_aluno((*r)->dir);
        }
    }
}

int cor_aluno(Aluno *r){
    int cor; 
    if (r == NULL) {
        cor = 0;
    
    }else {
        cor = r->cor;
    }
    return cor;
}


int buscar_aluno(Aluno *r, int mat) {
  int achou;

  if (r != NULL) {
    if (r->info.matricula == mat) {

      achou = 1;

    } else if (mat < r->info.matricula) {

      achou = buscar_aluno(r->esq, mat);
    } else {
      achou = buscar_aluno(r->dir, mat);
    }
  } else {
    achou = 0;
  }
  return achou;
}
Aluno *ler_dados_aluno(Aluno *r, Curso *raiz) {

  Aluno *novo =(Aluno *)malloc(sizeof(Aluno));
  
  if (novo != NULL) {
    if (raiz == NULL) {

    printf("Impossivel cadastra aluno, pois não tem curso ainda \n");

  } else {
    int mat;

    printf("Digite a matricula do aluno :");
    scanf("%d", &mat);
    while (buscar_aluno(r, mat)) {
      printf("a matricula do aluno ja existe, tente novamente :");
      scanf("%d", &mat);
    }
    char nome[MAX_NOME];
    printf("Digite o nome do aluno :");
    scanf("%99[^\n]", nome);
    getchar(); // limpa o buffer

    int cod;

    printf("Digite o codigo do seu curso:");
    scanf("%d", &cod);

    while (buscar_curso(raiz, cod)) {
      printf("Digite o codigo do seu curso novamente:");
      scanf("%d", &cod);
    }

    int ano;
    printf("Digite o ano ingresante: ");
    scanf("%d", &ano);

    int semestre;
    printf("Digite o semestre ingresante: ");
    scanf("%d", &semestre);

    novo->info.matricula = mat;
    strcpy(novo->info.nome, nome);
    novo->info.cod_curso = cod;
    novo->info.ano_ingresso = ano;
    novo->info.semestre_ingresso = semestre;
    novo->cor = 1;
    novo->esq = NULL;
    novo->dir = NULL;
  }
  
  }
  

  return novo;
}

int inserir_no(Aluno **r, Aluno *novo) {
  int sucesso;

  if ((*r) == NULL) {

    (*r) = novo;
    sucesso = 1;
  } else {
    if (novo->info.matricula < (*r)->info.matricula) {

       sucesso = inserir_aluno(&((*r)->esq), novo);
    }else {
         sucesso = inserir_aluno(&((*r)->dir), novo);
    }
  }

  if (cor_aluno((*r)->esq)== 0 && cor_aluno((*r)->dir)== 1 ) {

    rotacionar_esq_aluno(r);
  
  }
  if (cor_aluno((*r)->esq)== 1 && cor_aluno((*r)->esq->esq)== 1) {
    rotacionar_dir_aluno(r);
  
  }
  if (cor_aluno((*r)->esq)== 1 && cor_aluno((*r)->dir)== 1) {
    troca_cor_aluno(r);
  
  }
 return  sucesso;
}
int inserir_aluno(Aluno **r,  Aluno* novo){

    int sucesso;
    sucesso =inserir_no(r, novo);
    if ((*r)!=NULL) {
        (*r)->cor=0;

    
    }
    return sucesso;
}



// --------------------------------------------------------------------------------------



int buscar_curso(Curso *r, int cod) {
  int achou;

  if (r != NULL) {
    if (r->info.cod_curso == cod) {

      achou = 1;

    } else if (cod < r->info.cod_curso) {

      achou = buscar_curso(r->esq, cod);
    } else {
      achou = buscar_curso(r->dir, cod);
    }
  } else {
    achou = 0;
  }
  return achou;
}
