#ifndef HANOI
#define HANOI

#define DISCOS 5
#define ESTADOS 243

// Apenas um disco muda de pino.
// O disco movido é o topo da pilha de origem.
// Ele vai para um pino vazio ou sobre um disco maior.


typedef struct no No;
typedef struct estado Estado;
typedef struct grafo Grafo;


void adicionarAresta(Grafo *, int , int );
void inicializarGrafo(Grafo *);
Grafo *criarListaAdjacencia(Estado *);
void destruirGrafo(Grafo *g);
void mostrarVizinhos(Grafo *, int);
void dijkstra(Grafo *, int, int, Estado *);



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


void mostrarEstadoIndice(Estado *, int);

int buscarEstado(Estado *, Estado *);

int estadosIguais(Estado *, Estado *);

int estadoValido(Estado *);

int menorDistancia(int *, int *);

void mostrarCaminho(int *, int, Estado *);

void executarPrograma();
void executarAutomatico(Estado *);
void executarManual(Estado *);
void resolverProblema(Estado *, Estado *, Estado *);
int lerPino(int);
// função que vai executar o benchmark, testando o tempo de execução do algoritmo de Dijkstra para resolver o problema da Torre de Hanoi para os 243 estados possíveis. Ela pode medir o tempo gasto para encontrar a solução para cada estado inicial e calcular a média do tempo gasto para todos os estados.
void executarBenchmark(Estado *estados);
#endif