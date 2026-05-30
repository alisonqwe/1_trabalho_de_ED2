#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

int main() {
  Nobase *cursos;
  Nobase *alunos;
  Nobase *temporario;

  cursos = NULL;
  alunos = NULL;
  temporario = NULL;

  int menu;
  int controla_while;

  int cod_curso;
  int cod_disciplina;
  int ano_ingresso;
  int quantidade_blocos;
  int bloco;
  int carga_horaria;
  int matricula;

  controla_while = 1;

  while (controla_while) {
    printf("\n========================================\n");
    printf("          SISTEMA ACADEMICO\n");
    printf("========================================\n");
    printf(" CADASTROS\n");
    printf("  1  - Cadastrar Curso\n");
    printf("  2  - Cadastrar Aluno\n");
    printf("  3  - Cadastrar Disciplina\n");
    printf("----------------------------------------\n");
    printf(" CONSULTAS\n");
    printf("  4  - Mostrar alunos de um curso\n");
    printf("  5  - Mostrar alunos de um curso por ano\n");
    printf("  6  - Mostrar quantidade de alunos de um curso\n");
    printf("  7  - Mostrar cursos em ordem crescente\n");
    printf("  8  - Mostrar dados de um curso\n");
    printf("  9  - Mostrar cursos por quantidade de blocos\n");
    printf("  10 - Mostrar disciplinas de um curso\n");
    printf("  11 - Mostrar dados de uma disciplina\n");
    printf("  12 - Mostrar disciplinas de um bloco\n");
    printf("  13 - Mostrar disciplinas por carga horaria\n");
    printf("----------------------------------------\n");
    printf(" REMOCOES\n");
    printf("  14 - Remover disciplina de um curso\n");
    printf("  15 - Remover curso sem disciplinas\n");
    printf("  16 - Remover aluno\n");
    printf("----------------------------------------\n");
    printf("  0  - Sair\n");
    printf("========================================\n");
    printf("Opcao: ");
    scanf("%d", &menu);

    switch (menu) {

    /* I - Cadastrar Curso */
    case 1:
      printf("\n--- CADASTRAR CURSO ---\n");

      temporario = ler_dados_curso(cursos);

      if (temporario != NULL) {
        if (inserir(&cursos, temporario) == 1) {
          printf("\nCurso cadastrado com sucesso!\n");
          temporario = NULL;
        } else {
          free(temporario);
          temporario = NULL;
          printf("\nERRO: Nao foi possivel cadastrar o curso.\n");
        }
      } else {
        printf("\nERRO: Falha na alocacao do curso.\n");
      }

      break;

    /* II - Cadastrar Aluno */
    case 2:
      printf("\n--- CADASTRAR ALUNO ---\n");

      if (cursos == NULL) {
        printf("ERRO: Cadastre um curso antes de cadastrar alunos.\n");
      } else {
        temporario = ler_dados_aluno(alunos, cursos);

        if (temporario != NULL) {
          if (inserir(&alunos, temporario) == 1) {
            printf("\nAluno cadastrado com sucesso!\n");
            temporario = NULL;
          } else {
            free(temporario);
            temporario = NULL;
            printf("\nERRO: Nao foi possivel cadastrar o aluno.\n");
          }
        } else {
          printf("\nERRO: Falha na alocacao do aluno.\n");
        }
      }

      break;

    /* III - Cadastrar Disciplina */
    case 3:
      printf("\n--- CADASTRAR DISCIPLINA ---\n");

      if (cursos == NULL) {
        printf("ERRO: Cadastre um curso antes de cadastrar disciplinas.\n");
      } else {
        if (ler_dados_disciplinas(cursos) == 1)
          printf("\nDisciplina cadastrada com sucesso!\n");
        else
          printf("\nERRO: Nao foi possivel cadastrar a disciplina.\n");
      }

      break;

    /* IV - Imprimir matricula e nome dos alunos de um curso */
    case 4:
      printf("\n--- ALUNOS DE UM CURSO ---\n");

      if (alunos == NULL) {
        printf("Nenhum aluno cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        imprimir_matricula_nome_alunos(alunos, cod_curso);
      }

      break;

    /* V - Imprimir alunos de um curso por ano de ingresso */
    case 5:
      printf("\n--- ALUNOS DE UM CURSO POR ANO ---\n");

      if (alunos == NULL) {
        printf("Nenhum aluno cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        printf("Ano de ingresso: ");
        scanf("%d", &ano_ingresso);

        imprimir_matricula_nome_alunos_curso_ano(
            alunos,
            cod_curso,
            ano_ingresso
        );
      }

      break;

    /* VI - Mostrar quantos alunos tem um determinado curso */
    case 6:
      printf("\n--- QUANTIDADE DE ALUNOS DO CURSO ---\n");

      if (alunos == NULL) {
        printf("Nenhum aluno cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        quante_alunos_curso(alunos, cod_curso);
      }

      break;

    /* VII - Imprimir arvore de cursos em ordem crescente */
    case 7:
      printf("\n--- CURSOS EM ORDEM CRESCENTE ---\n");

      if (cursos == NULL)
        printf("Nenhum curso cadastrado.\n");
      else
        imprimir_cursos_cresente(cursos);

      break;

    /* VIII - Imprimir dados de um curso pelo codigo */
    case 8:
      printf("\n--- DADOS DE UM CURSO ---\n");

      if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        imprimir_curso_codigo(cursos, cod_curso);
      }

      break;

    /* IX - Imprimir cursos com a mesma quantidade de blocos */
    case 9:
      printf("\n--- CURSOS POR QUANTIDADE DE BLOCOS ---\n");

      if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
      } else {
        printf("Quantidade de blocos: ");
        scanf("%d", &quantidade_blocos);

        imprimir_curso_iguais_quant_blocos(cursos, quantidade_blocos);
      }

      break;

    /* X - Imprimir disciplinas de um curso */
    case 10:
      printf("\n--- DISCIPLINAS DE UM CURSO ---\n");

      if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        imprimir_disciplinas_do_curso(cursos, cod_curso);
      }

      break;

    /* XI - Imprimir dados de uma disciplina */
    case 11:
      printf("\n--- DADOS DE UMA DISCIPLINA ---\n");

      if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        printf("Codigo da disciplina: ");
        scanf("%d", &cod_disciplina);

        imprimir_disciplina_do_curso(cursos, cod_curso, cod_disciplina);
      }

      break;

    /* XII - Imprimir disciplinas de um bloco */
    case 12:
      printf("\n--- DISCIPLINAS DE UM BLOCO ---\n");

      if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        printf("Numero do bloco: ");
        scanf("%d", &bloco);

        imprimir_disciplinas_bloco_curso(cursos, cod_curso, bloco);
      }

      break;

    /* XIII - Imprimir disciplinas por carga horaria */
    case 13:
      printf("\n--- DISCIPLINAS POR CARGA HORARIA ---\n");

      if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        printf("Carga horaria: ");
        scanf("%d", &carga_horaria);

        imprimir_disciplinas_curso_carga_horaria(
            cursos,
            cod_curso,
            carga_horaria
        );
      }

      break;

    /* XIV - Excluir disciplina de um curso */
    case 14:
      printf("\n--- REMOVER DISCIPLINA ---\n");

      if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        printf("Codigo da disciplina: ");
        scanf("%d", &cod_disciplina);

        if (remover_disciplina_curso(&cursos, cod_curso, cod_disciplina) == 1)
          printf("\nDisciplina removida com sucesso!\n");
        else
          printf("\nERRO: Disciplina nao encontrada ou curso invalido.\n");
      }

      break;

    /* XV - Excluir curso sem disciplinas cadastradas */
    case 15:
      printf("\n--- REMOVER CURSO ---\n");

      if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
      } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        if (remover_curso_sem_disciplinas(&cursos, cod_curso) == 1)
          printf("\nCurso removido com sucesso!\n");
        else
          printf("\nERRO: Curso nao encontrado ou possui disciplinas cadastradas.\n");
      }

      break;

    /* XVI - Remover aluno */
    case 16:
      printf("\n--- REMOVER ALUNO ---\n");

      if (alunos == NULL) {
        printf("Nenhum aluno cadastrado.\n");
      } else {
        printf("Matricula do aluno: ");
        scanf("%d", &matricula);

        if (remover_no(&alunos, matricula) == 1)
          printf("\nAluno removido com sucesso!\n");
        else
          printf("\nERRO: Aluno nao encontrado.\n");
      }

      break;

    case 0:
      printf("\nSaindo...\n");
      controla_while = 0;
      break;

    default:
      printf("\nOpcao invalida! Tente novamente.\n");
    }
  }

  return 0;
}