#include <stdio.h>
#include <stdlib.h>
#include "memoria45.h"


// =====================================================
// === FUNÇÕES DA LETRA A - CADASTRO DA ÁRVORE =========
// =====================================================

static int calcularBlocoInicial(long long enderecoInicial) {
    int bloco;

    bloco = enderecoInicial / TAM_BLOCO;

    return bloco;
}

static int calcularBlocoFinal(long long enderecoFinal) {
    int bloco;

    bloco = enderecoFinal / TAM_BLOCO;

    return bloco;
}

static long long calcularEnderecoInicial(int blocoInicial) {
    long long endereco;

    endereco = blocoInicial * TAM_BLOCO;

    return endereco;
}

static long long calcularEnderecoFinal(int blocoFinal) {
    long long endereco;

    endereco = ((long long)(blocoFinal + 1) * TAM_BLOCO) - 1;

    return endereco;
}

static Situacao alternarSituacao(Situacao situacaoAtual) {
    Situacao proximaSituacao;

    if (situacaoAtual == LIVRE) {
        proximaSituacao = OCUPADO;
    } else {
        proximaSituacao = LIVRE;
    }

    return proximaSituacao;
}

static NoMemoria *criarNo(Situacao situacao, long long enderecoInicial, long long enderecoFinal) {
    NoMemoria *novo;

    novo = (NoMemoria *) malloc(sizeof(NoMemoria));

    if (novo != NULL) {
        novo->situacao = situacao;
        novo->enderecoInicial = enderecoInicial;
        novo->enderecoFinal = enderecoFinal;
        novo->blocoInicial = calcularBlocoInicial(enderecoInicial);
        novo->blocoFinal = calcularBlocoFinal(enderecoFinal);
        novo->anterior = NULL;
        novo->proximo = NULL;
    }

    return novo;
}

static void inserirNoFim(Arvore45Memoria *arvore, NoMemoria *novo) {
    if (novo != NULL) {
        if (arvore->inicio == NULL) {
            arvore->inicio = novo;
            arvore->fim = novo;
        } else {
            arvore->fim->proximo = novo;
            novo->anterior = arvore->fim;
            arvore->fim = novo;
        }

        arvore->quantidadeNos++;
    }
}

static void atualizarNoPorBlocos(NoMemoria *no, int blocoInicial, int blocoFinal) {
    if (no != NULL) {
        no->blocoInicial = blocoInicial;
        no->blocoFinal = blocoFinal;
        no->enderecoInicial = calcularEnderecoInicial(blocoInicial);
        no->enderecoFinal = calcularEnderecoFinal(blocoFinal);
    }
}

void inicializarArvore(Arvore45Memoria *arvore, long long totalBlocos) {
    arvore->inicio = NULL;
    arvore->fim = NULL;
    arvore->quantidadeNos = 0;
    arvore->totalBlocos = totalBlocos;
    arvore->ultimoEndereco = (totalBlocos * TAM_BLOCO) - 1;
}

void cadastrarArvore(Arvore45Memoria *arvore) {
    char caractereSituacao;
    Situacao situacaoAtual;
    long long enderecoInicial;
    long long enderecoFinal;
    long long proximoEnderecoInicial;
    int terminou;
    NoMemoria *novo;

    terminou = 0;

    printf("\n=== CADASTRO DA MEMORIA ===\n");
    printf("Ultimo endereco da memoria: %lld\n", arvore->ultimoEndereco);

    printf("Informe a situacao do primeiro no [L/O]: ");
    scanf(" %c", &caractereSituacao);

    if (caractereSituacao == 'L' || caractereSituacao == 'l') {
        situacaoAtual = LIVRE;
    } else {
        situacaoAtual = OCUPADO;
    }

    printf("Informe o endereco inicial do primeiro no: ");
    scanf("%lld", &enderecoInicial);

    printf("Informe o endereco final do primeiro no: ");
    scanf("%lld", &enderecoFinal);

    novo = criarNo(situacaoAtual, enderecoInicial, enderecoFinal);
    inserirNoFim(arvore, novo);

    proximoEnderecoInicial = enderecoFinal + 1;

    if (enderecoFinal >= arvore->ultimoEndereco) {
        terminou = 1;
    }

    while (terminou == 0) {
        situacaoAtual = alternarSituacao(situacaoAtual);

        printf("\nProximo no sera automaticamente: %c\n", situacaoAtual);
        printf("Endereco inicial automatico: %lld\n", proximoEnderecoInicial);
        printf("Informe o endereco final do no: ");
        scanf("%lld", &enderecoFinal);

        if (enderecoFinal > arvore->ultimoEndereco) {
            enderecoFinal = arvore->ultimoEndereco;
        }

        novo = criarNo(situacaoAtual, proximoEnderecoInicial, enderecoFinal);
        inserirNoFim(arvore, novo);

        proximoEnderecoInicial = enderecoFinal + 1;

        if (enderecoFinal >= arvore->ultimoEndereco) {
            terminou = 1;
        }
    }
}

void imprimirArvore(Arvore45Memoria *arvore) {
    NoMemoria *atual;
    int contador;

    atual = arvore->inicio;
    contador = 1;

    printf("\n=== ESTADO ATUAL DA MEMORIA ===\n");

    while (atual != NULL) {
        printf("\nNo %d\n", contador);
        printf("Situacao: %c\n", atual->situacao);
        printf("Bloco inicial: %d\n", atual->blocoInicial);
        printf("Bloco final: %d\n", atual->blocoFinal);
        printf("Endereco inicial: %lld\n", atual->enderecoInicial);
        printf("Endereco final: %lld\n", atual->enderecoFinal);

        atual = atual->proximo;
        contador++;
    }

    printf("\nQuantidade de nos: %d\n", arvore->quantidadeNos);
}

void destruirArvore(Arvore45Memoria *arvore) {
    NoMemoria *atual;
    NoMemoria *proximo;

    atual = arvore->inicio;

    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    arvore->inicio = NULL;
    arvore->fim = NULL;
    arvore->quantidadeNos = 0;
}


// =====================================================
// === FUNÇÕES DA LETRA B - ALOCAÇÃO DE MEMÓRIA ========
// =====================================================

static int quantidadeBlocosDoNoB(NoMemoria *no) {
    int quantidade;

    quantidade = 0;

    if (no != NULL) {
        quantidade = no->blocoFinal - no->blocoInicial + 1;
    }

    return quantidade;
}

static void removerNoB(Arvore45Memoria *arvore, NoMemoria *no) {
    if (no != NULL) {
        if (no->anterior != NULL) {
            no->anterior->proximo = no->proximo;
        } else {
            arvore->inicio = no->proximo;
        }

        if (no->proximo != NULL) {
            no->proximo->anterior = no->anterior;
        } else {
            arvore->fim = no->anterior;
        }

        free(no);
        arvore->quantidadeNos--;
    }
}

static void inserirDepoisB(Arvore45Memoria *arvore, NoMemoria *referencia, NoMemoria *novo) {
    if (referencia != NULL && novo != NULL) {
        novo->anterior = referencia;
        novo->proximo = referencia->proximo;

        if (referencia->proximo != NULL) {
            referencia->proximo->anterior = novo;
        } else {
            arvore->fim = novo;
        }

        referencia->proximo = novo;
        arvore->quantidadeNos++;
    }
}

static void concatenarOcupadosB(Arvore45Memoria *arvore, NoMemoria *no) {
    NoMemoria *base;
    NoMemoria *vizinho;

    base = no;

    /*
        Se o no alocado ficou ao lado de outro no ocupado à esquerda,
        os dois representam uma região contínua ocupada.
        Então o no da esquerda absorve o no atual.
    */
    if (base != NULL && base->anterior != NULL && base->anterior->situacao == OCUPADO) {
        vizinho = base->anterior;

        vizinho->blocoFinal = base->blocoFinal;
        vizinho->enderecoFinal = base->enderecoFinal;

        removerNoB(arvore, base);
        base = vizinho;
    }

    /*
        Depois da possível fusão com a esquerda, verifica a direita.
        Se o próximo também for ocupado, ele é absorvido pelo no base.
    */
    if (base != NULL && base->proximo != NULL && base->proximo->situacao == OCUPADO) {
        vizinho = base->proximo;

        base->blocoFinal = vizinho->blocoFinal;
        base->enderecoFinal = vizinho->enderecoFinal;

        removerNoB(arvore, vizinho);
    }
}

void alocarMemoria(Arvore45Memoria *arvore, int quantidadeBlocos) {
    NoMemoria *atual;
    NoMemoria *escolhido;
    NoMemoria *restanteLivre;
    int encontrou;
    int blocosDisponiveis;
    int blocoInicialAlocado;
    int blocoFinalAlocado;
    int blocoInicialRestante;
    int blocoFinalRestante;

    atual = arvore->inicio;
    escolhido = NULL;
    encontrou = 0;

    /*
        Busca o primeiro no livre que tenha quantidade suficiente
        de blocos para atender à solicitação.
    */
    while (atual != NULL && encontrou == 0) {
        if (atual->situacao == LIVRE && quantidadeBlocosDoNoB(atual) >= quantidadeBlocos) {
            escolhido = atual;
            encontrou = 1;
        } else {
            atual = atual->proximo;
        }
    }

    if (escolhido != NULL) {
        blocosDisponiveis = quantidadeBlocosDoNoB(escolhido);

        printf("\nNo encontrado para alocacao:\n");
        printf("Blocos: %d ate %d\n", escolhido->blocoInicial, escolhido->blocoFinal);
        printf("Enderecos: %lld ate %lld\n", escolhido->enderecoInicial, escolhido->enderecoFinal);

        if (blocosDisponiveis == quantidadeBlocos) {
            /*
                Caso exato:
                todo o no livre passa a ser ocupado.
            */
            escolhido->situacao = OCUPADO;

            /*
                Depois da mudança de estado, pode ocorrer:
                OCUPADO + OCUPADO.
                Por isso é necessário concatenar.
            */
            concatenarOcupadosB(arvore, escolhido);
        } else {
            /*
                Caso maior que o necessário:
                o no livre será dividido em duas partes:

                1) Parte inicial: vira OCUPADA.
                2) Parte restante: continua LIVRE.
            */
            blocoInicialAlocado = escolhido->blocoInicial;
            blocoFinalAlocado = escolhido->blocoInicial + quantidadeBlocos - 1;

            blocoInicialRestante = blocoFinalAlocado + 1;
            blocoFinalRestante = escolhido->blocoFinal;

            escolhido->situacao = OCUPADO;
            atualizarNoPorBlocos(escolhido, blocoInicialAlocado, blocoFinalAlocado);

            restanteLivre = criarNo(
                LIVRE,
                calcularEnderecoInicial(blocoInicialRestante),
                calcularEnderecoFinal(blocoFinalRestante)
            );

            inserirDepoisB(arvore, escolhido, restanteLivre);

            /*
                A parte ocupada pode encostar em outro no ocupado
                que já existia antes dela.
            */
            concatenarOcupadosB(arvore, escolhido);
        }

        printf("\nAlocacao realizada com sucesso.\n");
    } else {
        printf("\nNao existe no livre suficiente para essa alocacao.\n");
    }
}


// =====================================================
// === FUNÇÕES DA LETRA C - LIBERAÇÃO DE MEMÓRIA =======
// =====================================================

static void removerNoC(Arvore45Memoria *arvore, NoMemoria *no) {
    if (no != NULL) {
        if (no->anterior != NULL) {
            no->anterior->proximo = no->proximo;
        } else {
            arvore->inicio = no->proximo;
        }

        if (no->proximo != NULL) {
            no->proximo->anterior = no->anterior;
        } else {
            arvore->fim = no->anterior;
        }

        free(no);
        arvore->quantidadeNos--;
    }
}

static void inserirDepoisC(Arvore45Memoria *arvore, NoMemoria *referencia, NoMemoria *novo) {
    if (referencia != NULL && novo != NULL) {
        novo->anterior = referencia;
        novo->proximo = referencia->proximo;

        if (referencia->proximo != NULL) {
            referencia->proximo->anterior = novo;
        } else {
            arvore->fim = novo;
        }

        referencia->proximo = novo;
        arvore->quantidadeNos++;
    }
}

static void concatenarLivresC(Arvore45Memoria *arvore, NoMemoria *no) {
    NoMemoria *base;
    NoMemoria *vizinho;

    base = no;

    /*
        Se a região liberada ficou ao lado de um no livre à esquerda,
        os dois nós são unidos em um único intervalo livre.
    */
    if (base != NULL && base->anterior != NULL && base->anterior->situacao == LIVRE) {
        vizinho = base->anterior;

        vizinho->blocoFinal = base->blocoFinal;
        vizinho->enderecoFinal = base->enderecoFinal;

        removerNoC(arvore, base);
        base = vizinho;
    }

    /*
        Após tratar a esquerda, verifica a direita.
        Se o próximo no também for livre, ele é absorvido.
    */
    if (base != NULL && base->proximo != NULL && base->proximo->situacao == LIVRE) {
        vizinho = base->proximo;

        base->blocoFinal = vizinho->blocoFinal;
        base->enderecoFinal = vizinho->enderecoFinal;

        removerNoC(arvore, vizinho);
    }
}

void liberarMemoriaPorBlocos(Arvore45Memoria *arvore, int blocoInicial, int blocoFinal) {
    NoMemoria *atual;
    NoMemoria *escolhido;
    NoMemoria *livre;
    NoMemoria *ocupadoDireita;
    int encontrou;

    atual = arvore->inicio;
    escolhido = NULL;
    encontrou = 0;

    /*
        Procura um no ocupado que contenha completamente
        o intervalo de blocos que será liberado.
    */
    while (atual != NULL && encontrou == 0) {
        if (
            atual->situacao == OCUPADO &&
            blocoInicial >= atual->blocoInicial &&
            blocoFinal <= atual->blocoFinal
        ) {
            escolhido = atual;
            encontrou = 1;
        } else {
            atual = atual->proximo;
        }
    }

    if (escolhido != NULL) {
        if (blocoInicial == escolhido->blocoInicial && blocoFinal == escolhido->blocoFinal) {
            /*
                Caso 1:
                o intervalo liberado é exatamente o no inteiro.
            */
            escolhido->situacao = LIVRE;
            concatenarLivresC(arvore, escolhido);
        } else if (blocoInicial == escolhido->blocoInicial) {
            /*
                Caso 2:
                libera apenas o começo do no ocupado.

                O no original vira LIVRE no começo.
                A parte final continua OCUPADA em um novo no.
            */
            livre = escolhido;

            atualizarNoPorBlocos(livre, blocoInicial, blocoFinal);
            livre->situacao = LIVRE;

            ocupadoDireita = criarNo(
                OCUPADO,
                calcularEnderecoInicial(blocoFinal + 1),
                calcularEnderecoFinal(escolhido->blocoFinal)
            );

            inserirDepoisC(arvore, livre, ocupadoDireita);
            concatenarLivresC(arvore, livre);
        } else if (blocoFinal == escolhido->blocoFinal) {
            /*
                Caso 3:
                libera apenas o final do no ocupado.

                O no original permanece OCUPADO no início.
                Um novo no LIVRE é criado após ele.
            */
            atualizarNoPorBlocos(escolhido, escolhido->blocoInicial, blocoInicial - 1);

            livre = criarNo(
                LIVRE,
                calcularEnderecoInicial(blocoInicial),
                calcularEnderecoFinal(blocoFinal)
            );

            inserirDepoisC(arvore, escolhido, livre);
            concatenarLivresC(arvore, livre);
        } else {
            /*
                Caso 4:
                libera uma parte no meio do no ocupado.

                O no ocupado é dividido em três partes:

                1) Ocupado à esquerda.
                2) Livre no meio.
                3) Ocupado à direita.
            */
            int blocoFinalOriginal;

            blocoFinalOriginal = escolhido->blocoFinal;

            atualizarNoPorBlocos(escolhido, escolhido->blocoInicial, blocoInicial - 1);

            livre = criarNo(
                LIVRE,
                calcularEnderecoInicial(blocoInicial),
                calcularEnderecoFinal(blocoFinal)
            );

            ocupadoDireita = criarNo(
                OCUPADO,
                calcularEnderecoInicial(blocoFinal + 1),
                calcularEnderecoFinal(blocoFinalOriginal)
            );

            inserirDepoisC(arvore, escolhido, livre);
            inserirDepoisC(arvore, livre, ocupadoDireita);
            concatenarLivresC(arvore, livre);
        }

        printf("\nLiberacao realizada com sucesso.\n");
    } else {
        printf("\nNao existe no ocupado contendo completamente esse intervalo.\n");
    }
}

void liberarMemoriaPorEnderecos(Arvore45Memoria *arvore, long long enderecoInicial, long long enderecoFinal) {
    int blocoInicial;
    int blocoFinal;

    blocoInicial = calcularBlocoInicial(enderecoInicial);
    blocoFinal = calcularBlocoFinal(enderecoFinal);

    liberarMemoriaPorBlocos(arvore, blocoInicial, blocoFinal);
}