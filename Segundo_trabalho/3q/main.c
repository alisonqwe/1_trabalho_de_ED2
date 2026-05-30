#include <stdio.h>
#include "memoria45.h"

/*
    Limpa o buffer usado na main.
*/
void limpar_buffer_main() {
    int c;

    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

int main() {
    No45 *raiz = NULL;
    int opcao = -1;

    while (opcao != 0) {
        printf("\n===== GERENCIADOR DE MEMORIA - ARVORE 4-5 =====\n");
        printf("1 - Cadastrar memoria\n");
        printf("2 - Imprimir memoria\n");
        printf("3 - Alocar memoria\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida.\n");
            opcao = -1;
            limpar_buffer_main();
        } else {
            limpar_buffer_main();

            if (opcao == 1) {
                cadastrar_memoria(&raiz);
            } else if (opcao == 2) {
                printf("\n===== MEMORIA CADASTRADA =====\n");

                if (raiz == NULL) {
                    printf("Nenhuma memoria cadastrada.\n");
                } else {
                    imprimir_arvore(raiz);
                }
            } else if (opcao == 3) {
                alocar_memoria(&raiz);
            }else if (opcao == 0) {
                printf("Encerrando o programa...\n");
            } else {
                printf("Opcao invalida.\n");
            }
        }
    }

    liberar_arvore(raiz);

    return 0;
}