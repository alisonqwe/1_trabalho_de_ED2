#include "arvore.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <threads.h>
#include <time.h>


#define MAX_NOME 100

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
  Nobase *endereço_disciplina;



};
struct infdicipina{

  int cod_disciplinas;
  char nome_disciplina[MAX_NOME];
  int bloco;
  int carga_horaria;


};

typedef enum {
  Vermelho,
  Preto
}Cor;

typedef enum{
  CURSO,
  ALUNO,
  DISCIPLINA


} Tipo_dado;


union dado{
  InfCurso info_curso;
  InfAluno info_aluno;
  InfDisciplina info_disciplina;



};


struct nobase{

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
void rotacionar_esq(Nobase **r){
    Nobase *auxi =(*r)->dir;
    (*r)->dir = auxi->esq;
    auxi->esq = (*r);
    auxi->cor=(*r)->cor;
    (*r)->cor = Vermelho;
    (*r) = auxi;
    
}

void rotacionar_dir(Nobase **r){
    Nobase *auxi =(*r)->esq;
    (*r)->esq = auxi->dir;
    auxi->dir = (*r);
    auxi->cor=(*r)->cor;
    (*r)->cor = Vermelho;
    (*r) = auxi;
}

void troca_cor(Nobase **r) {
    if (*r != NULL) {
        if ((*r)->cor == Vermelho) {
          (*r)->cor = Preto;
        }else{
          (*r)->cor = Vermelho;

        }
    

    if ((*r)->esq != NULL) {
            if ((*r)->esq->cor == Vermelho) {
              (*r)->esq->cor = Preto;
            }else {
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

int cor(Nobase *r){
    int cor; 
    if (r == NULL) {
        cor = Preto;
    
    }else {
        cor = r->cor;
    }
    return cor;
}


int buscar_aluno(Nobase *aluno, int mat) {
  int achou;

  if (aluno != NULL) {
    if (aluno->dado.info_aluno.matricula == mat) {

      achou = 1;

    } else if (mat < aluno->dado.info_aluno.matricula ) {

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

  Nobase *novo =NULL;
  
 
    if (curso == NULL) {

    printf("Impossivel cadastra aluno, pois não tem curso ainda \n");

    } else {
       
    novo =(Nobase *)malloc(sizeof(Nobase));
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
    strcpy( novo->dado.info_aluno.nome, nome);
    novo->dado.info_aluno.cod_curso = cod;
    novo->dado.info_aluno.ano_ingresso = ano;
     novo->dado.info_aluno.semestre_ingresso = semestre;
    novo->cor = Vermelho;
    novo->tipo=ALUNO;
    novo->esq = NULL;
    novo->dir = NULL;
  }
  
  }
  

  return novo;
}

int inserir_no(Nobase **r, Nobase *novo) {
  int sucesso;

  if ((*r) == NULL) {

    (*r) = novo;
    sucesso = 1;
  } else {
    if (novo->tipo == ALUNO) {
      if (novo->dado.info_aluno.matricula < (*r)->dado.info_aluno.matricula) {

       sucesso = inserir_no(&((*r)->esq), novo);
       }else {
         sucesso = inserir_no(&((*r)->dir), novo);
    
      }
    
    }else if (novo->tipo == CURSO) {
      if (novo->dado.info_curso.cod_curso< (*r)->dado.info_curso.cod_curso) {

       sucesso = inserir_no(&((*r)->esq), novo);
       }else {
         sucesso = inserir_no(&((*r)->dir), novo);
    
      }

    
    }else {
      if (novo->dado.info_disciplina.cod_disciplinas< (*r)->dado.info_disciplina.cod_disciplinas) {

       sucesso = inserir_no(&((*r)->esq), novo);
       }else {
         sucesso = inserir_no(&((*r)->dir), novo);
    
      }
      
    }
  }

  if (cor((*r)->esq)== Preto && cor((*r)->dir)== Vermelho) {

    rotacionar_esq(r);
  
  }
  if (cor((*r)->esq)== Vermelho && cor((*r)->esq->esq)== Vermelho) {
    rotacionar_dir(r);
  
  }
  if (cor((*r)->esq)== Vermelho && cor((*r)->dir)== Vermelho) {
    troca_cor(r);
  
  }
 return  sucesso;
}
int inserir(Nobase **r,  Nobase* novo){

    int sucesso =0;
    if (novo!= NULL) {
      sucesso =inserir_no(r, novo);
         if ((*r)!=NULL) {
           (*r)->cor= Preto;

    
        }
    
    }
    
    return sucesso;
}



// --------------------------------------------------------------------------------------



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
