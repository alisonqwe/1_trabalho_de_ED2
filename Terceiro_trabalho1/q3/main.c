#include "q3.h"
#include <stdio.h>

int main() {
  Grafo *g = NULL;

  lerGrafo(&g);

  int origem;
  int destino;

  printf("\nOrigem: ");
  scanf("%d", &origem);

  printf("Destino: ");
  scanf("%d", &destino);

  caminhoMaisConfiavel(g, origem, destino);

  return 0;
}