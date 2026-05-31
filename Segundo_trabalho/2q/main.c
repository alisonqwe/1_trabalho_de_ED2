#include <stdio.h>
#include <string.h>
#include "arv23.h"

void exibirMenu();
void inserir_dados_teste(Nobase **raiz_cursos, Nobase **raiz_alunos);

int main() {
    Nobase *raiz_cursos = NULL;
    Nobase *raiz_alunos = NULL;

    int opcao = -1;
    int cod_curso, cod_disciplina, ano_ingresso, qtd_blocos, bloco, carga_horaria, quant;
    
    // Variáveis auxiliares para o seu motor de inserção 'inserir_no'
    Dado info_inserir;
    Dado elemento_sobe;
    int resp_insercao; // Variável exigida pelo seu ponteiro int *resp

    // Ponteiros auxiliares para navegação e remoção
    Nobase *curso_alvo = NULL;
    Nobase *curso_encontrado = NULL;
    Nobase *curso_remover = NULL;
    Nobase *sub_disciplinas = NULL;

    // Carrega dados iniciais automaticamente usando a sua função correta
    inserir_dados_teste(&raiz_cursos, &raiz_alunos);

    while (opcao != 0) {
        exibirMenu();
        printf("Digite a opcao desejada: ");
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida! Digite um numero.\n");
            while (getchar() != '\n'); 
            continue;
        }
        printf("\n------------------------------------------------------\n");

        switch (opcao) {
            case 1:
                printf("[1] Cadastrar Novo Curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &info_inserir.info_curso.cod_curso);
                printf("Digite o nome do curso: ");
                scanf(" %[^\n]", info_inserir.info_curso.nome_curso);
                printf("Digite a quantidade de blocos: ");
                scanf("%d", &info_inserir.info_curso.quant_blocos);
                info_inserir.info_curso.num_semanas = 16; 
                info_inserir.info_curso.endereço_disciplina = NULL; 

                // Chamada exata da sua função: pai é NULL, passa a raiz, o dado, o elemento que sobe e a resposta
                inserir_no(NULL, &raiz_cursos, info_inserir, &elemento_sobe, &resp_insercao);
                
                // Na sua lógica interna, se criou ou adicionou no nó, altera a raiz se houve quebra
                if (resp_insercao == 1) {
                    printf("Curso cadastrado com sucesso!\n");
                } else {
                    printf("Erro ao cadastrar curso ou curso ja existente.\n");
                }
                break;

            case 2:
                printf("[2] Cadastrar Nova Disciplina em um Curso\n");
                printf("Digite o codigo do curso onde quer inserir a disciplina: ");
                scanf("%d", &cod_curso);

                curso_alvo = busca(raiz_cursos, cod_curso);
                if (curso_alvo != NULL) {
                    printf("Digite o codigo da disciplina: ");
                    scanf("%d", &info_inserir.info_disciplina.cod_disciplinas); 
                    printf("Digite o nome da disciplina: ");
                    scanf(" %[^\n]", info_inserir.info_disciplina.nome_disciplina);
                    printf("Digite o bloco: ");
                    scanf("%d", &info_inserir.info_disciplina.bloco);
                    printf("Digite a carga horaria: ");
                    scanf("%d", &info_inserir.info_disciplina.carga_horaria);

                    // Localiza o ponteiro correto da subárvore de disciplinas do curso
                    if (curso_alvo->info1.info_curso.cod_curso == cod_curso) {
                        inserir_no(NULL, &(curso_alvo->info1.info_curso.endereço_disciplina), info_inserir, &elemento_sobe, &resp_insercao);
                    } else if (curso_alvo->num_infos == 2 && curso_alvo->info2.info_curso.cod_curso == cod_curso) {
                        inserir_no(NULL, &(curso_alvo->info2.info_curso.endereço_disciplina), info_inserir, &elemento_sobe, &resp_insercao);
                    }
                    
                    printf("Processo de insercao de disciplina concluido.\n");
                } else {
                    printf("Erro: Curso %d nao encontrado.\n", cod_curso);
                }
                break;

            case 3:
                printf("[3] Cadastrar Novo Aluno\n");
                printf("Digite a matricula do aluno: ");
                scanf("%d", &info_inserir.info_aluno.matricula);
                printf("Digite o nome do aluno: ");
                scanf(" %[^\n]", info_inserir.info_aluno.nome);
                printf("Digite o codigo do curso do aluno: ");
                scanf("%d", &info_inserir.info_aluno.cod_curso);
                printf("Digite o ano de ingresso: ");
                scanf("%d", &info_inserir.info_aluno.ano_ingresso);
                info_inserir.info_aluno.semestre_ingresso = 1;

                // Chamada da sua função para a árvore de alunos
                inserir_no(NULL, &raiz_alunos, info_inserir, &elemento_sobe, &resp_insercao);
                
                if (resp_insercao == 1) {
                    printf("Aluno cadastrado com sucesso!\n");
                } else {
                    printf("Erro ao cadastrar aluno.\n");
                }
                break;

            case 4:
                printf("[4] Imprimir matricula e nome dos alunos de um curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                imprimir_matricula_nome_alunos(raiz_alunos, cod_curso);
                break;

            case 5:
                printf("[5] Imprimir alunos por curso e ano de ingresso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite o ano de ingresso: ");
                scanf("%d", &ano_ingresso);
                imprimir_matricula_nome_alunos_curso_ano(raiz_alunos, cod_curso, ano_ingresso);
                break;

            case 6:
                printf("[6] Mostrar quantidade de alunos de um curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                cont_alunos(raiz_alunos, cod_curso,&quant);
                printf("quatidade = %d",quant);
                break;

            case 7:
                printf("[7] Imprimir arvore de cursos em ordem crescente\n");
                imprimir_cursos_cresente(raiz_cursos);
                break;

            case 8:
                printf("[8] Imprimir dados de um curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                imprimir_curso_codigo(raiz_cursos, cod_curso);
                break;

            case 9:
                printf("[9] Imprimir cursos com a mesma quantidade de blocos\n");
                printf("Digite a quantidade de blocos: ");
                scanf("%d", &qtd_blocos);
                imprimir_curso_iguais_quant_blocos(raiz_cursos, qtd_blocos);
                break;

            case 10:
                printf("[10] Imprimir arvore de disciplinas em ordem crescente\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                imprimir_disciplinas_do_curso(raiz_cursos, cod_curso);
                break;

            case 11:
                printf("[11] Imprimir dados de uma disciplina\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite o codigo da disciplina: ");
                scanf("%d", &cod_disciplina);
                imprimir_disciplina_do_curso(raiz_cursos, cod_curso, cod_disciplina);
                break;

            case 12:
                printf("[12] Imprimir disciplinas de um bloco de um curso\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite o numero do bloco: ");
                scanf("%d", &bloco);
                imprimir_disciplinas_bloco_curso(raiz_cursos, cod_curso, bloco);
                break;

            case 13:
                printf("[13] Imprimir disciplinas de um curso por carga horaria\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite a carga horaria: ");
                scanf("%d", &carga_horaria);
                imprimir_disciplinas_curso_carga_horaria(raiz_cursos, cod_curso, carga_horaria);
                break;

            case 14:
                printf("[14] Excluir uma disciplina\n");
                printf("Digite o codigo do curso: ");
                scanf("%d", &cod_curso);
                printf("Digite o codigo da disciplina a ser excluida: ");
                scanf("%d", &cod_disciplina);

                curso_encontrado = busca(raiz_cursos, cod_curso);
                if (curso_encontrado != NULL) {
                    if (curso_encontrado->info1.info_curso.cod_curso == cod_curso) {
                        if (remover_no(&(curso_encontrado->info1.info_curso.endereço_disciplina), cod_disciplina))
                            printf("Disciplina removida com sucesso!\n");
                        else
                            printf("Erro: Disciplina nao encontrada.\n");
                    } else if (curso_encontrado->num_infos == 2 && curso_encontrado->info2.info_curso.cod_curso == cod_curso) {
                        if (remover_no(&(curso_encontrado->info2.info_curso.endereço_disciplina), cod_disciplina))
                            printf("Disciplina removida com sucesso!\n");
                        else
                            printf("Erro: Disciplina nao encontrada.\n");
                    }
                } else {
                    printf("Erro: Curso nao encontrado.\n");
                }
                break;

            case 15:
                printf("[15] Excluir um curso (sem disciplinas cadastradas)\n");
                printf("Digite o codigo do curso a ser excluido: ");
                scanf("%d", &cod_curso);

                curso_remover = busca(raiz_cursos, cod_curso);
                if (curso_remover != NULL) {
                    sub_disciplinas = NULL;

                    if (curso_remover->info1.info_curso.cod_curso == cod_curso) {
                        sub_disciplinas = curso_remover->info1.info_curso.endereço_disciplina;
                    } else if (curso_remover->num_infos == 2 && curso_remover->info2.info_curso.cod_curso == cod_curso) {
                        sub_disciplinas = curso_remover->info2.info_curso.endereço_disciplina;
                    }

                    if (sub_disciplinas == NULL) {
                        if (remover_no(&raiz_cursos, cod_curso)) {
                            printf("Curso removido com sucesso!\n");
                        } else {
                            printf("Erro ao remover o curso.\n");
                        }
                    } else {
                        printf("Nao eh possivel excluir: O curso possui disciplinas cadastradas.\n");
                    }
                } else {
                    printf("Erro: Curso nao encontrado.\n");
                }
                break;

            case 0:
                printf("Saindo do programa...\n");
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }
        printf("\n------------------------------------------------------\n");
    }
    return 0;
}

void exibirMenu() {
    printf("\n==================== MENU PRINCIPAL ====================\n");
    printf(" 1. Cadastrar Curso\n");
    printf(" 2. Cadastrar Disciplina em um Curso\n");
    printf(" 3. Cadastrar Aluno\n");
    printf(" 4. Alunos de um curso (Matricula e Nome)\n");
    printf(" 5. Alunos por curso e ano de ingresso\n");
    printf(" 6. Quantidade de alunos de um curso\n");
    printf(" 7. Imprimir arvore de cursos (Ordem Crescente)\n");
    printf(" 8. Imprimir dados de um curso especifico\n");
    printf(" 9. Cursos com uma mesma quantidade de blocos\n");
    printf("10. Disciplinas de um curso (Ordem Crescente)\n");
    printf("11. Dados de uma disciplina de um curso\n");
    printf("12. Disciplinas de um determinado bloco de um curso\n");
    printf("13. Disciplinas de um curso com a mesma carga horaria\n");
    printf("14. Excluir uma disciplina\n");
    printf("15. Excluir um curso (sem disciplinas vinculadas)\n");
    printf(" 0. Sair\n");
    printf("========================================================\n");
}

void inserir_dados_teste(Nobase **raiz_cursos, Nobase **raiz_alunos) {
    Dado c1, c2, d1, d2, a1, a2, aux;
    int resp;

    // Ajusta o tipo do nó antes de enviar para a árvore (conforme seu .h)
    // Cadastra Curso 10
    c1.info_curso.cod_curso = 10;
    strcpy(c1.info_curso.nome_curso, "Ciencia da Computacao");
    c1.info_curso.quant_blocos = 8;
    c1.info_curso.num_semanas = 16;
    c1.info_curso.endereço_disciplina = NULL;
    inserir_no(NULL, raiz_cursos, c1, &aux, &resp);

    // Cadastra Curso 20
    c2.info_curso.cod_curso = 20;
    strcpy(c2.info_curso.nome_curso, "Sistemas de Informacao");
    c2.info_curso.quant_blocos = 8;
    c2.info_curso.num_semanas = 16;
    c2.info_curso.endereço_disciplina = NULL;
    inserir_no(NULL, raiz_cursos, c2, &aux, &resp);

    // Cadastra Disciplinas no Curso 10
    Nobase *curso10 = busca(*raiz_cursos, 10);
    if(curso10 != NULL) {
        d1.info_disciplina.cod_disciplinas = 101;
        strcpy(d1.info_disciplina.nome_disciplina, "Estrutura de Dados");
        d1.info_disciplina.bloco = 3;
        d1.info_disciplina.carga_horaria = 60;
        
        d2.info_disciplina.cod_disciplinas = 102;
        strcpy(d2.info_disciplina.nome_disciplina, "Algoritmos");
        d2.info_disciplina.bloco = 1;
        d2.info_disciplina.carga_horaria = 60;

        inserir_no(NULL, &(curso10->info1.info_curso.endereço_disciplina), d1, &aux, &resp);
        inserir_no(NULL, &(curso10->info1.info_curso.endereço_disciplina), d2, &aux, &resp);
    }

    // Cadastra Alunos
    a1.info_aluno.matricula = 202601;
    strcpy(a1.info_aluno.nome, "Carlos Silva"); // No seu .h o campo chama 'nome' na struct InfAluno
    a1.info_aluno.cod_curso = 10;
    a1.info_aluno.ano_ingresso = 2026;
    a1.info_aluno.semestre_ingresso = 1;
    inserir_no(NULL, raiz_alunos, a1, &aux, &resp);

    a2.info_aluno.matricula = 202602;
    strcpy(a2.info_aluno.nome, "Ana Costa");
    a2.info_aluno.cod_curso = 10;
    a2.info_aluno.ano_ingresso = 2026;
    a2.info_aluno.semestre_ingresso = 1;
    inserir_no(NULL, raiz_alunos, a2, &aux, &resp);
}