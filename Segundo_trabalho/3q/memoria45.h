#ifndef GERENCIADOR_H
#define GERENCIADOR_H

#define TAM_BLOCO 1048576LL
#define MAX_CHAVES 4
#define OVERFLOW_CHAVES 5
#define OVERFLOW_FILHOS 6
#define MIN_CHAVES 2

typedef struct {
    char situacao; // 'L' livre ou 'O' ocupado
    long long bloco_inicio;
    long long bloco_fim;
    long long endereco_inicio;
    long long endereco_fim;
} RegistroMemoria;

typedef struct No45 {
    int quantidade; // quantidade de chaves no nó
    int folha;      // 1 se for folha, 0 se não for

    RegistroMemoria chaves[OVERFLOW_CHAVES];
    struct No45 *filhos[OVERFLOW_FILHOS];
} No45;

No45 *criar_no(int folha);

/*  Letra A:
*/
//---------------------------------------------------------------------------------
void inserir_arvore45(No45 **raiz, RegistroMemoria registro);
void cadastrar_memoria(No45 **raiz);
void imprimir_arvore(No45 *raiz);
void liberar_arvore(No45 *raiz);
//---------------------------------------------------------------------------------

/*  Letra B:
*/
//---------------------------------------------------------------------------------
void alocar_memoria(No45 **raiz);
long long quantidade_blocos_registro(RegistroMemoria registro);
RegistroMemoria criar_registro_por_blocos(char situacao,long long bloco_inicio,long long bloco_fim);
long long ler_quantidade_blocos_alocacao();
int buscar_livre_suficiente(No45 *raiz,long long quantidade,RegistroMemoria *encontrado);
int buscar_anterior(No45 *raiz,long long bloco_inicio,RegistroMemoria *anterior);
int buscar_posterior(No45 *raiz,long long bloco_inicio,RegistroMemoria *posterior);
void remover_chave_do_no(No45 *no, int posicao);
RegistroMemoria maior_registro(No45 *raiz);
void emprestar_da_esquerda(No45 *pai, int posicao);
void emprestar_da_direita(No45 *pai, int posicao);
void unir_com_direita(No45 *pai, int posicao);
void corrigir_subocupacao(No45 *pai, int posicao);
void remover_recursivo_45(No45 *no,long long bloco_inicio);
void remover_arvore45(No45 **raiz,long long bloco_inicio);

//---------------------------------------------------------------------------------


/*  Letra C:
*/
//---------------------------------------------------------------------------------
void liberar_blocos_memoria(No45 **raiz);
//---------------------------------------------------------------------------------

#endif