#include <stdio.h>
#include "memoria45.h"

/*
    Limpa o buffer usado na main.
*/
void limpar_buffer_main()
{
    int c;

    do
    {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

int main()
{
    No45 *raiz;
    int opcao;
    int controla_while;

    raiz = NULL;
    controla_while = 1;

    while (controla_while)
    {
        printf("\n========================================\n");
        printf(" GERENCIADOR DE MEMORIA - ARVORE 4-5\n");
        printf("========================================\n");
        printf(" CADASTRO\n");
        printf("  1 - Cadastrar memoria\n");
        printf("----------------------------------------\n");
        printf(" CONSULTAS\n");
        printf("  2 - Imprimir memoria\n");
        printf("----------------------------------------\n");
        printf(" OPERACOES\n");
        printf("  3 - Alocar memoria\n");
        printf("  4 - Liberar blocos\n");
        printf("----------------------------------------\n");
        printf("  0 - Sair\n");
        printf("========================================\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        limpar_buffer_main();

        switch (opcao)
        {

        /* I - Cadastrar memoria */
        case 1:
            printf("\n--- CADASTRAR MEMORIA ---\n");

            if (raiz != NULL)
            {
                printf("ERRO: A memoria ja foi cadastrada.\n");
            }
            else
            {
                cadastrar_memoria(&raiz);

                if (raiz != NULL)
                    printf("\nMemoria cadastrada com sucesso!\n");
                else
                    printf("\nERRO: Nao foi possivel cadastrar a memoria.\n");
            }

            break;

        /* II - Imprimir memoria */
        case 2:
            printf("\n--- MEMORIA CADASTRADA ---\n");

            if (raiz == NULL)
                printf("Nenhuma memoria cadastrada.\n");
            else
                imprimir_arvore(raiz);

            break;

        /* III - Alocar memoria */
        case 3:
            printf("\n--- ALOCAR MEMORIA ---\n");

            if (raiz == NULL)
                printf("ERRO: Cadastre a memoria antes de alocar blocos.\n");
            else
                alocar_memoria(&raiz);

            break;

        /* IV - Liberar blocos */
        case 4:
            printf("\n--- LIBERAR BLOCOS ---\n");

            if (raiz == NULL)
                printf("ERRO: Cadastre a memoria antes de liberar blocos.\n");
            else
                liberar_blocos_memoria(&raiz);

            break;

        case 0:
            printf("\nEncerrando o programa...\n");
            controla_while = 0;
            break;

        default:
            printf("\nOpcao invalida! Tente novamente.\n");
        }
    }


    liberar_arvore(raiz);

    return 0;
}