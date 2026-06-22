#ifndef HANOI
#define HANOI

#define DISCOS 5
#define ESTADOS 243

// Apenas um disco muda de pino.
// O disco movido é o topo da pilha de origem.
// Ele vai para um pino vazio ou sobre um disco maior.

typedef struct estado Estado;


void gerarEstados(Estado **);

void mostrarEstado(Estado);

void mostrarTodosEstados(Estado *);

int diferencaEstados(Estado, Estado);

int discoMovido(Estado *, Estado *);

int movimentoValido(Estado *, Estado *);

Estado *criarEstado(int, int, int, int, int);

void destruirEstado(Estado *);

int discoNoTopo(Estado *, int);

int destinoValido(Estado *, int, int);

int **criarMatrizAdjacencia(Estado *);

void mostrarMatriz(int **);

void liberarMatriz(int **);

void mostrarEstadoIndice(Estado *, int);

int buscarEstado(Estado *, Estado *);

int estadosIguais(Estado *, Estado *);

int estadoValido(Estado *);

void dijkstra(int **, int, int, Estado *);

int menorDistancia(int *, int *);

void mostrarCaminho(int *, int, Estado *);

void executarPrograma();
void executarAutomatico(Estado *);
void executarManual(Estado *);
void resolverProblema(Estado *, Estado *, Estado *);
int lerPino(int);



// função que vai executar e marcar o tempo de execução do algoritmo de dijkstra para todos os estados do grafo   
void executarBenchmark(Estado *);
#endif