
#ifndef Q3
#define Q3

#define MAX 100

typedef struct grafo Grafo;

void inicializarGrafo(Grafo **, int );

void adicionarAresta(Grafo *,int ,int ,float );

void caminhoMaisConfiavel(Grafo *, int ,int );

int maiorConfianca(float*,int *,int );


void mostrarCaminho(int*,int );

void lerGrafo(Grafo **);







#endif