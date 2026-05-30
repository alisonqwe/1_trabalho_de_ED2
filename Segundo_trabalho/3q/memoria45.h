#ifndef GERENCIADOR_H
#define GERENCIADOR_H

#define TAM_BLOCO 1048576LL

typedef enum {
    LIVRE = 'L',
    OCUPADO = 'O'
} Situacao;

typedef struct NoMemoria {
    Situacao situacao;
    int blocoInicial;
    int blocoFinal;
    long long enderecoInicial;
    long long enderecoFinal;

    struct NoMemoria *anterior;
    struct NoMemoria *proximo;
} NoMemoria;

typedef struct {
    NoMemoria *inicio;
    NoMemoria *fim;
    int quantidadeNos;
    long long totalBlocos;
    long long ultimoEndereco;
} Arvore45Memoria;


// =====================================================
// === FUNÇÕES DA LETRA A - CADASTRO DA ÁRVORE =========
// =====================================================

void inicializarArvore(Arvore45Memoria *arvore, long long totalBlocos);
void cadastrarArvore(Arvore45Memoria *arvore);
void imprimirArvore(Arvore45Memoria *arvore);
void destruirArvore(Arvore45Memoria *arvore);


// =====================================================
// === FUNÇÕES DA LETRA B - ALOCAÇÃO DE MEMÓRIA ========
// =====================================================

void alocarMemoria(Arvore45Memoria *arvore, int quantidadeBlocos);


// =====================================================
// === FUNÇÕES DA LETRA C - LIBERAÇÃO DE MEMÓRIA =======
// =====================================================

void liberarMemoriaPorBlocos(Arvore45Memoria *arvore, int blocoInicial, int blocoFinal);
void liberarMemoriaPorEnderecos(Arvore45Memoria *arvore, long long enderecoInicial, long long enderecoFinal);

#endif