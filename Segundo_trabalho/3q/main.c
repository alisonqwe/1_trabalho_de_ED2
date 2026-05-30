#include <stdio.h>
#include "memoria45.h"

int main() {
    Arvore45Memoria arvore;
    int opcao;
    int continuar;
    long long totalBlocos;
    int quantidadeBlocos;
    int blocoInicial;
    int blocoFinal;
    long long enderecoInicial;
    long long enderecoFinal;

    continuar = 1;

    printf("Informe a quantidade total de blocos da memoria: ");
    scanf("%lld", &totalBlocos);

    inicializarArvore(&arvore, totalBlocos);

    while (continuar == 1) {
        printf("\n==============================\n");
        printf(" GERENCIADOR DE MEMORIA 4-5\n");
        printf("==============================\n");
        printf("1 - Letra A: cadastrar arvore\n");
        printf("2 - Letra A: imprimir arvore\n");
        printf("3 - Letra B: alocar memoria\n");
        printf("4 - Letra C: liberar por blocos\n");
        printf("5 - Letra C: liberar por enderecos\n");
        printf("0 - sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarArvore(&arvore);
                break;

            case 2:
                imprimirArvore(&arvore);
                break;

            case 3:
                printf("Quantidade de blocos para alocar: ");
                scanf("%d", &quantidadeBlocos);

                alocarMemoria(&arvore, quantidadeBlocos);
                break;

            case 4:
                printf("Bloco inicial para liberar: ");
                scanf("%d", &blocoInicial);

                printf("Bloco final para liberar: ");
                scanf("%d", &blocoFinal);

                liberarMemoriaPorBlocos(&arvore, blocoInicial, blocoFinal);
                break;

            case 5:
                printf("Endereco inicial para liberar: ");
                scanf("%lld", &enderecoInicial);

                printf("Endereco final para liberar: ");
                scanf("%lld", &enderecoFinal);

                liberarMemoriaPorEnderecos(&arvore, enderecoInicial, enderecoFinal);
                break;

            case 0:
                continuar = 0;
                break;

            default:
                printf("Opcao invalida.\n");
                break;
        }
    }

    destruirArvore(&arvore);

    return 0;
}