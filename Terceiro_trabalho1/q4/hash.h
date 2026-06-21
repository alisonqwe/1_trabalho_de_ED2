#ifndef HASH_H
#define HASH_H

// Estrutura da tabela hash
typedef struct {
    int *tabela;
    int tamanho;
    int quantidade;
    int colisoes;
} Hash;

// Protótipos das funções
void inicializar(Hash *h, int tamanho);
int extrair_digitos(int chave);
int metodo_quadratico(int valor, int *meio);
int funcao_hash(int chave, int tamanho);
int rehash(int endereco, int tamanho);
void inserir(Hash *h, int chave);
void exibir(Hash *h);
float densidade(Hash *h);
void liberar(Hash *h);

#endif