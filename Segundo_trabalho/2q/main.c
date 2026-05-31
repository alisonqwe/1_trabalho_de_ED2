#include <stdio.h>
#include <stdlib.h>
#include "arv23.h"

// Protótipo da função que exibe o menu na tela
void exibirMenu();

int main() {
    // Ponteiros para as raízes das árvores 2-3 do sistema
    Nobase *raiz_cursos = NULL;
    Nobase *raiz_alunos = NULL;

    int opcao = -1;
    
    // Variáveis auxiliares para leitura dos parâmetros digitados pelo usuário
    int cod_curso, cod_disciplina, ano_ingresso, qtd_blocos, bloco, carga_horaria, quant;
    
    // Variáveis auxiliares necessárias para a lógica interna de inserção/remoção
    Dado elemento_sobe;
    int resp_insercao;

    /* =====================================================================
       NOTA: Você deve carregar ou inserir seus dados iniciais nas árvores 
       (raiz_cursos e raiz_alunos) antes de começar a testar as buscas do menu.
       =====================================================================
    */

    while (opcao != 0) {
        exibirMenu();
        printf("Digite a opcao desejada: ");
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida! Digite um numero.\n");
            while (getchar() != '\n'); // Limpa o buffer do teclado para evitar loop infinito
            continue;
        }
        printf("\n------------------------------------------------------\n");

        switch (opcao) {
            case 1:
                printf("[1] Imprimir matricula e nome dos alunos de um curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                imprimir_matricula_nome_alunos(raiz_alunos, cod_curso); 
                break;

            case 2:
                printf("[2] Imprimir alunos por curso e ano de ingresso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite o ano de ingresso: ");
                scanf("%d", &ano_ingresso);
                imprimir_matricula_nome_alunos_curso_ano(raiz_alunos, cod_curso, ano_ingresso);
                break;

            case 3:
                printf("[3] Mostrar quantidade de alunos de um curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                cont_alunos(raiz_alunos, cod_curso,&quant);
                break;

            case 4:
                printf("[4] Imprimir arvore de cursos em ordem crescente\n");
                imprimir_cursos_cresente(raiz_cursos);
                break;

            case 5:
                printf("[5] Imprimir dados de um curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                imprimir_curso_codigo(raiz_cursos, cod_curso); 
                break;

            case 6:
                printf("[6] Imprimir cursos com a mesma quantidade de blocos\n");
                printf("Digite a quantidade de blocos: ");
                scanf("%d", &qtd_blocos);
                imprimir_curso_iguais_quant_blocos(raiz_cursos, qtd_blocos); 
                break;

            case 7:
                printf("[7] Imprimir arvore de disciplinas em ordem crescente\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                imprimir_disciplinas_do_curso(raiz_cursos, cod_curso);
                break;

            case 8:
                printf("[8] Imprimir dados de uma disciplina\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite o codigo da disciplina: ");
                scanf("%d", &cod_disciplina);
                imprimir_disciplina_do_curso(raiz_cursos, cod_curso, cod_disciplina); 
                break;

            case 9:
                printf("[9] Imprimir disciplinas de um bloco de um curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite o numero do bloco: ");
                scanf("%d", &bloco);
                imprimir_disciplinas_bloco_curso(raiz_cursos, cod_curso, bloco); 
                break;

            case 10:
                printf("[10] Imprimir disciplinas de um curso por carga horaria\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite a carga horaria: ");
                scanf("%d", &carga_horaria);
                imprimir_disciplinas_curso_carga_horaria(raiz_cursos, cod_curso, carga_horaria); 
                break;

            case 11:
                printf("[11] Excluir uma disciplina\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite o codigo da disciplina a ser excluida: ");
                scanf("%d", &cod_disciplina);

                // Busca o nó onde o curso está localizado
                Nobase *curso_encontrado = busca(raiz_cursos, cod_curso);
                if (curso_encontrado != NULL) {
                    // Identifica qual das informações do nó corresponde ao código buscado
                    if (curso_encontrado->info1.info_curso.cod_curso == cod_curso) {
                        if (remover_no(&(curso_encontrado->info1.info_curso.endereço_disciplina), cod_disciplina)) 
                            printf("Disciplina removida com sucesso!\n");
                        else
                            printf("Erro: Disciplina nao encontrada neste curso.\n");
                    } else if (curso_encontrado->num_infos == 2 && curso_encontrado->info2.info_curso.cod_curso == cod_curso) { 
                        if (remover_no(&(curso_encontrado->info2.info_curso.endereço_disciplina), cod_disciplina)) 
                            printf("Disciplina removida com sucesso!\n");
                        else
                            printf("Erro: Disciplina nao encontrada neste curso.\n");
                    }
                } else {
                    printf("Erro: Curso nao encontrado.\n");
                }
                break;

            case 12:
                printf("[12] Excluir um curso (sem disciplinas cadastradas)\n");
                printf("Digite o codigo do curso a ser excluido: ");
                scanf("%d", &cod_curso);

                // Busca o curso para validar a regra de negócio
                Nobase *curso_para_remover = busca(raiz_cursos, cod_curso); 
                if (curso_para_remover != NULL) {
                    Nobase *subarvore_disciplinas = NULL;

                    if (curso_para_remover->info1.info_curso.cod_curso == cod_curso) {
                        subarvore_disciplinas = curso_para_remover->info1.info_curso.endereço_disciplina;
                    } else if (curso_para_remover->num_infos == 2 && curso_para_remover->info2.info_curso.cod_curso == cod_curso) { 
                        subarvore_disciplinas = curso_para_remover->info2.info_curso.endereço_disciplina;
                    }

                    // Regra: Só remove se a árvore de disciplinas estiver vazia (NULL)
                    if (subarvore_disciplinas == NULL) {
                        if (remover_no(&raiz_cursos, cod_curso)) {
                            printf("Curso removido com sucesso!\n");
                        } else {
                            printf("Erro ao tentar remover o curso.\n");
                        }
                    } else {
                        printf("Nao eh possivel excluir: O curso possui disciplinas vinculadas.\n");
                    }
                } else {
                    printf("Erro: Curso nao encontrado.\n");
                }
                break;

            case 0:
                printf("Saindo do programa...\n");
                break;

            default:
                printf("Opcao invalida! Escolha um numero de 0 a 12.\n");
                break;
        }
        printf("\n------------------------------------------------------\n");
    }

    return 0;
}

void exibirMenu() {
    printf("\n==================== MENU PRINCIPAL ====================\n");
    printf(" 1. Alunos de um determinado curso (Matricula e Nome)\n");
    printf(" 2. Alunos por curso e ano de ingresso (Matricula e Nome)\n");
    printf(" 3. Quantidade de alunos de um determinado curso\n");
    printf(" 4. Imprimir arvore de cursos (Ordem Crescente)\n");
    printf(" 5. Imprimir dados de um curso especifico\n");
    printf(" 6. Cursos com uma mesma quantidade de blocos\n");
    printf(" 7. Disciplinas de um curso (Ordem Crescente por Codigo)\n");
    printf(" 8. Dados de uma disciplina de um curso\n");
    printf(" 9. Disciplinas de um determinado bloco de um curso\n");
    printf("10. Disciplinas de um curso com a mesma carga horaria\n");
    printf("11. Excluir uma disciplina dada a disciplina e o curso\n");
    printf("12. Excluir um curso (sem disciplinas vinculadas)\n");
    printf(" 0. Sair\n");
    printf("========================================================\n");
}