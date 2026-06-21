#include <stdio.h>
#include "hash.h"

int main() {

    Hash h;
    int tamanho;
    int quantidade;
    int chave;

    // Validação do tamanho
    printf("Digite o tamanho da tabela (>0): ");
    scanf("%d", &tamanho);

    while (tamanho <= 0) {
        printf("Valor invalido! Digite novamente: ");
        scanf("%d", &tamanho);
    }

    inicializar(&h, tamanho);

    // Validação da quantidade
    printf("Quantas chaves deseja inserir (>0): ");
    scanf("%d", &quantidade);

    while (quantidade <= 0) {
        printf("Valor invalido! Digite novamente: ");
        scanf("%d", &quantidade);
    }

    // Inserção das chaves com validação
    for (int i = 0; i < quantidade; i++) {

        printf("\nDigite a chave %d: ", i + 1);
        scanf("%d", &chave);

        while (chave <= 0) {
            printf("Chave invalida! Digite novamente: ");
            scanf("%d", &chave);
        }

        inserir(&h, chave);
    }

    exibir(&h);

    printf("\nTotal de colisoes: %d\n", h.colisoes);
    printf("Densidade da tabela: %.2f\n", densidade(&h));

    liberar(&h);

    return 0;
}