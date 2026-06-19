#include "q3.h"
#include <stdio.h>
#include <stdlib.h>

struct grafo {

  int numVertices;
  float mat[][MAX];
};

void inicializarGrafo(Grafo **g, int vertices) {
  *g = (Grafo *)malloc(sizeof(Grafo));
  (*g)->numVertices = vertices;

  for (int i = 0; i < vertices; i++) {
    for (int j = 0; j < vertices; j++) {
      (*g)->mat[i][j] = 0;
    }
  }
}

void adicionarAresta(Grafo *g, int origem, int destino, float confiabilidade) {
  g->mat[origem][destino] = confiabilidade;
}

int maiorConfianca(float *confianca, int *visitado, int n) {
  float maior = -1;
  int indice = -1;

  for (int i = 0; i < n; i++) {
    if (!visitado[i] && confianca[i] > maior) {
      maior = confianca[i];
      indice = i;
    }
  }

  return indice;
}

void mostrarCaminho(int *anterior, int destino) {
  if (destino != -1) {

    mostrarCaminho(anterior, anterior[destino]);

    printf("%d ", destino);
  }else
    {
        printf("Caminho não encontrado.");
    }
}

// Dijkstra
void caminhoMaisConfiavel(Grafo *g, int origem, int destino) {
  float confianca[MAX];

  int visitado[MAX];

  int anterior[MAX];
  // Inicialização:
  for (int i = 0; i < g->numVertices; i++) {
    confianca[i] = 0;
    visitado[i] = 0;
    anterior[i] = -1;
  }

  confianca[origem] = 1;
  //   Loop principal:
  for (int i = 0; i < g->numVertices; i++) {
    int atual = maiorConfianca(confianca, visitado, g->numVertices);

    if (atual != -1) {
      visitado[atual] = 1;
      //   inicializa os vizinhos
      for (int viz = 0; viz < g->numVertices; viz++) {
        if (g->mat[atual][viz] > 0) {
          float nova = confianca[atual] * g->mat[atual][viz];

          if (nova > confianca[viz]) {
            confianca[viz] = nova;
            anterior[viz] = atual;
          }
        }
      }
    }
  }
  //   Resultado:
  printf("\nConfiabilidade: %.4f\n", confianca[destino]);

  printf("Caminho: ");

  mostrarCaminho(anterior, destino);

  printf("\n");
}
void lerGrafo(Grafo **g) {
  int vertices;
  int arestas;

  printf("Numero de vertices: ");
  scanf("%d", &vertices);
//   vertices--;

  inicializarGrafo(g, vertices);

  printf("Numero de arestas: ");
  scanf("%d", &arestas);
//   arestas--;

  for (int i = 0; i < arestas; i++) {
    int origem;
    int destino;
    float confiabilidade;

    printf("\nAresta %d\n", i + 1);

    printf("Origem: ");
    scanf("%d", &origem);

    printf("Destino: ");
    scanf("%d", &destino);

    printf("Confiabilidade: ");
    scanf("%f", &confiabilidade);

    adicionarAresta(*g, origem, destino, confiabilidade);
  }
}
