#include "hanoi.h"
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct no {
  int destino;
  No *prox;
};

struct estado {
  int discos[DISCOS];
};

struct grafo {
  No *listas[ESTADOS];
};


// Gerar os 243 estados
void gerarEstados(Estado **lista) {
  *lista = (Estado *)malloc(sizeof(Estado) * ESTADOS);
  int indice = 0;

  for (int a = 1; a <= 3; a++) {
    for (int b = 1; b <= 3; b++) {
      for (int c = 1; c <= 3; c++) {
        for (int d = 1; d <= 3; d++) {
          for (int e = 1; e <= 3; e++) {
            (*lista)[indice].discos[0] = a;
            (*lista)[indice].discos[1] = b;
            (*lista)[indice].discos[2] = c;
            (*lista)[indice].discos[3] = d;
            (*lista)[indice].discos[4] = e;

            indice++;
          }
        }
      }
    }
  }
}


void adicionarAresta(Grafo *g, int origem, int destino) {
  No *novo = (No *)malloc(sizeof(No));

  novo->destino = destino;
  novo->prox = g->listas[origem];

  g->listas[origem] = novo;
}

void inicializarGrafo(Grafo *g) {
  for (int i = 0; i < ESTADOS; i++) {
    g->listas[i] = NULL;
  }
}

Grafo *criarListaAdjacencia(Estado *estados) {
  Grafo *g = (Grafo *)malloc(sizeof(Grafo));

  inicializarGrafo(g);

  for (int i = 0; i < ESTADOS; i++) {
    for (int j = 0; j < ESTADOS; j++) {
      if (i != j) {
        if (movimentoValido(&estados[i], &estados[j])) {
          adicionarAresta(g, i, j);
        }
      }
    }
  }

  return g;
}

void destruirGrafo(Grafo *g) {
  for (int i = 0; i < ESTADOS; i++) {
    No *aux = g->listas[i];

    while (aux != NULL) {
      No *temp = aux;

      aux = aux->prox;

      free(temp);
    }
  }

  free(g);
}

void mostrarVizinhos(Grafo *g, int estado) {
  No *aux = g->listas[estado];

  printf("\nEstado %d liga com:\n", estado);

  while (aux != NULL) {
    printf("%d ", aux->destino);

    aux = aux->prox;
  }

  printf("\n");
}

void mostrarEstado(Estado e) {
  printf("[");

  for (int i = 0; i < DISCOS; i++) {
    printf("%d", e.discos[i]);

    if (i < DISCOS - 1)
      printf(",");
  }

  printf("]\n");
}

void mostrarTodosEstados(Estado *estados) {
  for (int i = 0; i < ESTADOS; i++) {
    mostrarEstado(estados[i]);
  }
}

int diferencaEstados(Estado e1, Estado e2) {
  int diferencas = 0;

  for (int i = 0; i < DISCOS; i++) {
    if (e1.discos[i] != e2.discos[i]) {
      diferencas++;
    }
  }

  return diferencas;
}

int discoMovido(Estado *e1, Estado *e2) {
  int mudou = -1;
  int quantidade = 0;
  int resultado;

  for (int i = 0; i < DISCOS; i++) {
    if (e1->discos[i] != e2->discos[i]) {
      mudou = i;
      quantidade++;
    }
  }

  if (quantidade == 1) {
    resultado = mudou;
  } else {
    resultado = -1;
  }

  return resultado;
}

int movimentoValido(Estado *e1, Estado *e2) {
  int disco = discoMovido(e1, e2);
  int valido = 1;

  if (disco != -1) {

    if (!discoNoTopo(e1, disco)) {
      valido = 0;
    } else {
      int destino = e2->discos[disco];

      if (!destinoValido(e1, disco, destino)) {
        valido = 0;
      }
    }

  } else {
    valido = 0;
  }

  return valido;
}

Estado *criarEstado(int d1, int d2, int d3, int d4, int d5) {
  Estado *e = (Estado *)malloc(sizeof(Estado));

  e->discos[0] = d1;
  e->discos[1] = d2;
  e->discos[2] = d3;
  e->discos[3] = d4;
  e->discos[4] = d5;

  return e;
}

void destruirEstado(Estado *e) { free(e); }

int discoNoTopo(Estado *e, int disco) {
  int pino = e->discos[disco];
  int topo = 1;

  for (int i = 0; i < disco; i++) {
    if (e->discos[i] == pino) {
      topo = 0;
    }
  }

  return topo;
}

int destinoValido(Estado *e, int disco, int pinoDestino) {
  for (int i = 0; i < disco; i++) {
    if (e->discos[i] == pinoDestino) {
      return 0;
    }
  }

  return 1;
}

void mostrarEstadoIndice(Estado *estados, int indice) {
  mostrarEstado(estados[indice]);
}

int estadosIguais(Estado *e1, Estado *e2) {
  int iguais = 1;
  for (int i = 0; i < DISCOS; i++) {
    if (e1->discos[i] != e2->discos[i]) {
      iguais = 0;
    }
  }

  return iguais;
}

int estadoValido(Estado *e) {
  int valido = 1;

  for (int i = 0; i < DISCOS; i++) {
    if (e->discos[i] < 1 || e->discos[i] > 3) {
      valido = 0;
    }
  }

  return valido;
}

int buscarEstado(Estado *estados, Estado *procurado) {
  int indice = -1;
  for (int i = 0; i < ESTADOS; i++) {
    if (estadosIguais(&estados[i], procurado)) {
      indice = i;
    }
  }

  return indice;
}

int menorDistancia(int *dist, int *visitado) {
  int menor = 999999;
  int indice = -1;

  for (int i = 0; i < ESTADOS; i++) {
    if (!visitado[i] && dist[i] < menor) {
      menor = dist[i];
      indice = i;
    }
  }

  return indice;
}

void dijkstra(Grafo *g, int origem, int destino, Estado *estados) {
  int dist[ESTADOS];
  int visitado[ESTADOS];
  int anterior[ESTADOS];
  for (int i = 0; i < ESTADOS; i++) {
    dist[i] = 999999;
    visitado[i] = 0;
    anterior[i] = -1;
  }

  dist[origem] = 0;

  for (int i = 0; i < ESTADOS; i++) {

    int atual = menorDistancia(dist, visitado);

    if (atual != -1) {

      visitado[atual] = 1;

      No *aux = g->listas[atual];

      while (aux != NULL) {

        int viz = aux->destino;

        if (dist[atual] + 1 < dist[viz]) {

          dist[viz] = dist[atual] + 1;

          anterior[viz] = atual;
        }

        aux = aux->prox;
      }
    }
  }

  printf("\nMenor numero de movimentos: %d\n", dist[destino]);
  printf("\nCaminho:\n");

  mostrarCaminho(anterior, destino, estados);
}

void mostrarCaminho(int *anterior, int atual, Estado *estados) {

  if (atual != -1) {
    mostrarCaminho(anterior, anterior[atual], estados);
    mostrarEstadoIndice(estados, atual);
  }
}

void executarPrograma() {
  Estado *estados = NULL;

  gerarEstados(&estados);

  // Grafo *grafo = criarListaAdjacencia(estados);

  // mostrarVizinhos(grafo, 0);

  int opcao;

  do {
    printf("\n===== TORRE DE HANOI =====\n");
    printf("1 - Executar exemplo automatico\n");
    printf("2 - Informar estado inicial e final\n");
    printf("3 - Executar Benchmark de Tempo\n");
    printf("0 - Sair\n");
    printf("Opcao: ");
    scanf("%d", &opcao);

    switch (opcao) {
    case 1:
      executarAutomatico(estados);
      break;

    case 2:
      executarManual(estados);
      break;
    case 3:
      executarBenchmark(estados);
      break;

    case 0:
      printf("Encerrando programa...\n");
      break;

    default:
      printf("Opcao invalida!\n");
    }

  } while (opcao != 0);

  free(estados);
}

void executarAutomatico(Estado *estados) {
  Estado *inicio = criarEstado(1, 1, 1, 1, 1);

  Estado *fim = criarEstado(3, 3, 3, 3, 3);

  resolverProblema(estados, inicio, fim);

  destruirEstado(inicio);
  destruirEstado(fim);
}

void executarManual(Estado *estados) {
  int d1, d2, d3, d4, d5;

  printf("\nEstado inicial\n");

  d1 = lerPino(1);

  d2 = lerPino(2);

  d3 = lerPino(3);

  d4 = lerPino(4);

  d5 = lerPino(5);

  Estado *inicio = criarEstado(d1, d2, d3, d4, d5);

  if (estadoValido(inicio)) {
    printf("\nEstado final\n");

    d1 = lerPino(1);

    d2 = lerPino(2);

    d3 = lerPino(3);

    d4 = lerPino(4);

    d5 = lerPino(5);

    Estado *fim = criarEstado(d1, d2, d3, d4, d5);

    if (estadoValido(fim)) {

      resolverProblema(estados, inicio, fim);

      destruirEstado(inicio);
      destruirEstado(fim);
    } else {
      printf("Estado final invalido!\n");
      destruirEstado(inicio);
      destruirEstado(fim);
    }

  } else {
    printf("Estado inicial invalido!\n");
    destruirEstado(inicio);
  }
}

void resolverProblema(Estado *estados, Estado *inicio, Estado *fim) {
  int origem = buscarEstado(estados, inicio);

  int destino = buscarEstado(estados, fim);

  if (origem == destino) {
    printf("\nOs estados sao iguais.\n");
    printf("Movimentos necessarios: 0\n");
    return;
  }

  if (origem != -1 && destino != -1) {

    printf("\nIndice inicio: %d\n", origem);

    printf("Indice fim: %d\n", destino);

    Grafo *grafo = criarListaAdjacencia(estados);

    clock_t tempoInicio = clock();

    dijkstra(grafo, origem, destino, estados);

    clock_t tempoFim = clock();

    double tempo = (double)(tempoFim - tempoInicio) / CLOCKS_PER_SEC;

    printf("\nTempo de execucao: %.6f segundos\n", tempo);

    destruirGrafo(grafo);
  } else {
    printf("Estado invalido!\n");

    destruirEstado(inicio);
    destruirEstado(fim);

    return;
  }
}

int lerPino(int disco) {
  int pino;

  do {
    printf("Disco %d (1-3): ", disco);
    scanf("%d", &pino);

    if (pino < 1 || pino > 3) {
      printf("Pino invalido! Digite 1, 2 ou 3.\n");
    }

  } while (pino < 1 || pino > 3);

  return pino;
}



void executarBenchmark(Estado *estados) {
  Estado *inicio = criarEstado(1, 1, 1, 1, 1);
  Estado *fim = criarEstado(3, 3, 3, 3, 3);

  int origem = buscarEstado(estados, inicio);
  int destino = buscarEstado(estados, fim);

  if (origem != -1 && destino != -1) {
    int iteracoes = 100; // Executar 100 vezes para ter uma média precisa
    double tempoTotal = 0.0;
    
    printf("\nIniciando benchmark (Lista de Adjacencia) com %d iteracoes...\n", iteracoes);
    
    Grafo *grafo = criarListaAdjacencia(estados);

    for (int i = 0; i < iteracoes; i++) {
      clock_t tempoInicio = clock();
      
      // Executa o Dijkstra
      dijkstra(grafo, origem, destino, estados);
      
      clock_t tempoFim = clock();
      tempoTotal += (double)(tempoFim - tempoInicio) / CLOCKS_PER_SEC;
    }

    destruirGrafo(grafo);

    double tempoMedio = tempoTotal / iteracoes;
    printf("\n==================================================\n");
    printf("RESULTADO BENCHMARK - LISTA DE ADJACENCIA (Q2)\n");
    printf("Tempo total para %d execucoes: %.6f segundos\n", iteracoes, tempoTotal);
    printf("Tempo medio por execucao: %.6f segundos\n", tempoMedio);
    printf("==================================================\n");

  } else {
    printf("Estado invalido para benchmark!\n");
  }

  destruirEstado(inicio);
  destruirEstado(fim);
}

