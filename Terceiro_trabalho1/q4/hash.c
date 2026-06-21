#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "hash.h"

#define A 3
#define C -1

// Inicializa tabela
void inicializar(Hash *h, int tamanho) {
    h->tamanho = tamanho;
    h->quantidade = 0;
    h->colisoes = 0;

    h->tabela = (int *) malloc(tamanho * sizeof(int));

    for (int i = 0; i < tamanho; i++) {
        h->tabela[i] = -1;
    }

    srand(time(NULL));
}

// Extrai 2º, 3º e 4º dígitos
int extrair_digitos(int chave) {
    int temp = chave / 10;
    temp = temp % 1000;
    return temp;
}

// Método quadrático com detalhamento
int metodo_quadratico(int valor, int *meio) {
    long int quadrado = valor * valor;

    *meio = quadrado % 10000; // 4 dígitos

    int resultado = (*meio / 10) % 1000;

    return resultado;
}

// Função hash com passo a passo
int funcao_hash(int chave, int tamanho) {

    printf("\n--- Processando chave: %d ---\n", chave);

    int d = extrair_digitos(chave);
    printf("2º, 3º e 4º digitos: %d\n", d);

    int meio;
    int v = metodo_quadratico(d, &meio);

    printf("Quadrado: %ld\n", (long)d * d);
    printf("4 ultimos digitos: %04d\n", meio);
    printf("Digitos extraidos (2º-4º): %d\n", v);

    int pos = v % tamanho;
    printf("Hash (mod %d): %d\n", tamanho, pos);

    return pos;
}

// Rehash com fórmula + aleatoriedade
int rehash(int endereco, int tamanho) {
    int nova = (A * endereco + C) % tamanho;

    if (nova < 0) {
        nova += tamanho;
    }

    nova = (nova + rand()) % tamanho;

    printf("Nova posicao (rehash): %d\n", nova);

    return nova;
}

// Inserção com passo a passo
void inserir(Hash *h, int chave) {
    int pos = funcao_hash(chave, h->tamanho);
    int inicial = pos;
    int inserido = 0;

    while (inserido == 0) {

        if (h->tabela[pos] == -1) {
            printf("Inserido na posicao: %d\n", pos);
            h->tabela[pos] = chave;
            h->quantidade++;
            inserido = 1;
        } else {
            printf("Colisao na posicao: %d\n", pos);
            h->colisoes++;
            pos = rehash(pos, h->tamanho);

            if (pos == inicial) {
                printf("Sobrescrevendo na posicao: %d\n", pos);
                h->tabela[pos] = chave;
                inserido = 1;
            }
        }
    }
}

// Exibe tabela
void exibir(Hash *h) {
    printf("\n===== TABELA HASH =====\n");

    for (int i = 0; i < h->tamanho; i++) {
        if (h->tabela[i] == -1) {
            printf("Posicao [%2d] -> Vazio\n", i);
        } else {
            printf("Posicao [%2d] -> Chave: %d\n", i, h->tabela[i]);
        }
    }
}

// Densidade
float densidade(Hash *h) {
    return (float) h->quantidade / h->tamanho;
}

// Liberação
void liberar(Hash *h) {
    free(h->tabela);
}