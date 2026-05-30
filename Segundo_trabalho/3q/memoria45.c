#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "memoria45.h"

/*
    Limpa o buffer do teclado após leituras com scanf.
*/
void limpar_buffer() {
    int c;

    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

/*
    Cria um novo nó da Árvore 4-5.
*/
No45 *criar_no(int folha) {
    No45 *novo = (No45 *) malloc(sizeof(No45));

    if (novo == NULL) {
        printf("Erro ao alocar memoria.\n");
        exit(1);
    }

    novo->quantidade = 0;
    novo->folha = folha;

    for (int i = 0; i < OVERFLOW_FILHOS; i++) {
        novo->filhos[i] = NULL;
    }

    return novo;
}

/*
    Lê e valida a situação inicial do primeiro nó.
*/
char ler_situacao() {
    char situacao;
    int valido = 0;

    do {
        printf("Informe a situacao do primeiro no (L - livre / O - ocupado): ");
        scanf(" %c", &situacao);
        limpar_buffer();

        situacao = toupper(situacao);

        if (situacao == 'L' || situacao == 'O') {
            valido = 1;
        } else {
            printf("Situacao invalida. Digite apenas L ou O.\n");
        }

    } while (!valido);

    return situacao;
}

/*
    Lê e valida um endereço de memória.
*/
long long ler_endereco(char mensagem[]) {
    long long endereco;
    int leitura_valida = 0;

    do {
        printf("%s", mensagem);

        if (scanf("%lld", &endereco) == 1 && endereco >= 0) {
            leitura_valida = 1;
        } else {
            printf("Endereco invalido. Digite um numero maior ou igual a zero.\n");
            limpar_buffer();
        }

    } while (!leitura_valida);

    limpar_buffer();

    return endereco;
}

/*
    Alterna automaticamente entre Livre e Ocupado.
*/
char alternar_situacao(char situacao) {
    char nova_situacao = 'L';

    if (situacao == 'L') {
        nova_situacao = 'O';
    }

    return nova_situacao;
}

/*
    Cria um registro de memória com endereço e blocos calculados.
*/
RegistroMemoria criar_registro(char situacao,
                               long long endereco_inicio,
                               long long endereco_fim) {
    RegistroMemoria registro;

    registro.situacao = situacao;
    registro.endereco_inicio = endereco_inicio;
    registro.endereco_fim = endereco_fim;

    registro.bloco_inicio = endereco_inicio / TAM_BLOCO;
    registro.bloco_fim = endereco_fim / TAM_BLOCO;

    return registro;
}

/*
    Compara dois registros pelo bloco inicial.
*/
int comparar_registro(RegistroMemoria a, RegistroMemoria b) {
    int resultado = 0;

    if (a.bloco_inicio < b.bloco_inicio) {
        resultado = -1;
    } else if (a.bloco_inicio > b.bloco_inicio) {
        resultado = 1;
    }

    return resultado;
}

/*
    Divide um nó que ficou com 5 chaves.
    A chave do meio sobe para o pai.
*/
void dividir_no(No45 *no, RegistroMemoria *promovido, No45 **novo_direito) {
    int meio = 2;

    No45 *direito = criar_no(no->folha);

    *promovido = no->chaves[meio];

    direito->quantidade = 2;
    direito->chaves[0] = no->chaves[3];
    direito->chaves[1] = no->chaves[4];

    if (!no->folha) {
        direito->filhos[0] = no->filhos[3];
        direito->filhos[1] = no->filhos[4];
        direito->filhos[2] = no->filhos[5];

        no->filhos[3] = NULL;
        no->filhos[4] = NULL;
        no->filhos[5] = NULL;
    }

    no->quantidade = 2;
    *novo_direito = direito;
}

/*
    Insere recursivamente na Árvore 4-5.
*/
int inserir_recursivo(No45 *no,
                      RegistroMemoria registro,
                      RegistroMemoria *promovido,
                      No45 **novo_direito) {
    int houve_promocao = 0;
    int posicao;
    int i;

    if (no->folha) {
        i = no->quantidade - 1;

        while (i >= 0 && comparar_registro(registro, no->chaves[i]) < 0) {
            no->chaves[i + 1] = no->chaves[i];
            i--;
        }

        no->chaves[i + 1] = registro;
        no->quantidade++;

        if (no->quantidade > MAX_CHAVES) {
            dividir_no(no, promovido, novo_direito);
            houve_promocao = 1;
        }
    } else {
        i = no->quantidade - 1;

        while (i >= 0 && comparar_registro(registro, no->chaves[i]) < 0) {
            i--;
        }

        posicao = i + 1;

        RegistroMemoria promovido_filho;
        No45 *novo_filho_direito = NULL;

        int filho_promoveu = inserir_recursivo(no->filhos[posicao],
                                               registro,
                                               &promovido_filho,
                                               &novo_filho_direito);

        if (filho_promoveu) {
            for (i = no->quantidade - 1; i >= posicao; i--) {
                no->chaves[i + 1] = no->chaves[i];
            }

            for (i = no->quantidade; i >= posicao + 1; i--) {
                no->filhos[i + 1] = no->filhos[i];
            }

            no->chaves[posicao] = promovido_filho;
            no->filhos[posicao + 1] = novo_filho_direito;
            no->quantidade++;

            if (no->quantidade > MAX_CHAVES) {
                dividir_no(no, promovido, novo_direito);
                houve_promocao = 1;
            }
        }
    }

    return houve_promocao;
}

/*
    Insere um registro na Árvore 4-5.
*/
void inserir_arvore45(No45 **raiz, RegistroMemoria registro) {
    if (*raiz == NULL) {
        *raiz = criar_no(1);
        (*raiz)->chaves[0] = registro;
        (*raiz)->quantidade = 1;
    } else {
        RegistroMemoria promovido;
        No45 *novo_direito = NULL;

        int houve_promocao = inserir_recursivo(*raiz,
                                               registro,
                                               &promovido,
                                               &novo_direito);

        if (houve_promocao) {
            No45 *nova_raiz = criar_no(0);

            nova_raiz->chaves[0] = promovido;
            nova_raiz->filhos[0] = *raiz;
            nova_raiz->filhos[1] = novo_direito;
            nova_raiz->quantidade = 1;

            *raiz = nova_raiz;
        }
    }
}

/*
    Letra A:
    Cadastra os nós da memória.
*/
void cadastrar_memoria(No45 **raiz) {
    long long ultimo_endereco_memoria;
    long long endereco_inicio;
    long long endereco_fim;
    char situacao;
    int cadastro_finalizado = 0;

    if (*raiz != NULL) {
        liberar_arvore(*raiz);
        *raiz = NULL;
    }

    ultimo_endereco_memoria = ler_endereco("Informe o ultimo endereco da memoria: ");
    situacao = ler_situacao();

    do {
        endereco_inicio = ler_endereco("Informe o endereco inicial do primeiro no: ");

        if (endereco_inicio > ultimo_endereco_memoria) {
            printf("O endereco inicial nao pode ser maior que o ultimo endereco da memoria.\n");
        }

    } while (endereco_inicio > ultimo_endereco_memoria);

    do {
        endereco_fim = ler_endereco("Informe o endereco final do primeiro no: ");

        if (endereco_fim < endereco_inicio) {
            printf("O endereco final nao pode ser menor que o endereco inicial.\n");
        }

        if (endereco_fim > ultimo_endereco_memoria) {
            printf("O endereco final nao pode passar do ultimo endereco da memoria.\n");
        }

    } while (endereco_fim < endereco_inicio || endereco_fim > ultimo_endereco_memoria);

    RegistroMemoria registro = criar_registro(situacao, endereco_inicio, endereco_fim);
    inserir_arvore45(raiz, registro);

    if (endereco_fim == ultimo_endereco_memoria) {
        cadastro_finalizado = 1;
    }

    while (!cadastro_finalizado) {
        situacao = alternar_situacao(situacao);
        endereco_inicio = endereco_fim + 1;

        printf("\nProximo no sera: %s\n", situacao == 'L' ? "LIVRE" : "OCUPADO");
        printf("Endereco inicial calculado: %lld\n", endereco_inicio);

        do {
            endereco_fim = ler_endereco("Informe o endereco final do no: ");

            if (endereco_fim < endereco_inicio) {
                printf("O endereco final nao pode ser menor que o endereco inicial calculado.\n");
            }

            if (endereco_fim > ultimo_endereco_memoria) {
                printf("O endereco final nao pode passar do ultimo endereco da memoria.\n");
            }

        } while (endereco_fim < endereco_inicio || endereco_fim > ultimo_endereco_memoria);

        registro = criar_registro(situacao, endereco_inicio, endereco_fim);
        inserir_arvore45(raiz, registro);

        if (endereco_fim == ultimo_endereco_memoria) {
            cadastro_finalizado = 1;
        }
    }

    printf("\nCadastro da memoria finalizado com sucesso.\n");
}

/*
    Imprime um único registro de memória.
*/
void imprimir_registro(RegistroMemoria registro) {
    printf("[%c] Blocos %lld ate %lld | Enderecos %lld ate %lld\n",
           registro.situacao,
           registro.bloco_inicio,
           registro.bloco_fim,
           registro.endereco_inicio,
           registro.endereco_fim);
}

/*
    Imprime a árvore em ordem crescente.
*/
void imprimir_arvore(No45 *raiz) {
    if (raiz != NULL) {
        for (int i = 0; i < raiz->quantidade; i++) {
            imprimir_arvore(raiz->filhos[i]);
            imprimir_registro(raiz->chaves[i]);
        }

        imprimir_arvore(raiz->filhos[raiz->quantidade]);
    }
}

/*
    Libera todos os nós da árvore.
*/
void liberar_arvore(No45 *raiz) {
    if (raiz != NULL) {
        for (int i = 0; i <= raiz->quantidade; i++) {
            liberar_arvore(raiz->filhos[i]);
        }

        free(raiz);
    }
}



/*
    Letra B:
    Aloca um bloco de memória.
*/

long long quantidade_blocos_registro(RegistroMemoria registro) {
    return registro.bloco_fim - registro.bloco_inicio + 1;
}

RegistroMemoria criar_registro_por_blocos(char situacao,
                                           long long bloco_inicio,
                                           long long bloco_fim) {
    RegistroMemoria registro;

    registro.situacao = situacao;
    registro.bloco_inicio = bloco_inicio;
    registro.bloco_fim = bloco_fim;
    registro.endereco_inicio = bloco_inicio * TAM_BLOCO;
    registro.endereco_fim = ((bloco_fim + 1) * TAM_BLOCO) - 1;

    return registro;
}

long long ler_quantidade_blocos_alocacao() {
    long long quantidade;
    int valido = 0;

    do {
        printf("Informe a quantidade de blocos que deseja alocar: ");

        if (scanf("%lld", &quantidade) == 1 && quantidade > 0) {
            valido = 1;
        } else {
            printf("Quantidade invalida. Digite um valor maior que zero.\n");
            limpar_buffer();
        }

    } while (!valido);

    limpar_buffer();

    return quantidade;
}

int buscar_livre_suficiente(No45 *raiz,
                            long long quantidade,
                            RegistroMemoria *encontrado) {
    int achou = 0;
    int i = 0;

    if (raiz != NULL) {
        while (i < raiz->quantidade && !achou) {
            achou = buscar_livre_suficiente(raiz->filhos[i],
                                            quantidade,
                                            encontrado);

            if (!achou &&
                raiz->chaves[i].situacao == 'L' &&
                quantidade_blocos_registro(raiz->chaves[i]) >= quantidade) {
                *encontrado = raiz->chaves[i];
                achou = 1;
            }

            i++;
        }

        if (!achou) {
            achou = buscar_livre_suficiente(raiz->filhos[raiz->quantidade],
                                            quantidade,
                                            encontrado);
        }
    }

    return achou;
}

int buscar_anterior(No45 *raiz,
                    long long bloco_inicio,
                    RegistroMemoria *anterior) {
    int achou = 0;

    if (raiz != NULL) {
        for (int i = 0; i < raiz->quantidade; i++) {
            if (raiz->chaves[i].bloco_inicio < bloco_inicio) {
                if (!achou || raiz->chaves[i].bloco_inicio > anterior->bloco_inicio) {
                    *anterior = raiz->chaves[i];
                    achou = 1;
                }
            }

            if (buscar_anterior(raiz->filhos[i], bloco_inicio, anterior)) {
                achou = 1;
            }
        }

        if (buscar_anterior(raiz->filhos[raiz->quantidade],
                            bloco_inicio,
                            anterior)) {
            achou = 1;
        }
    }

    return achou;
}

int buscar_posterior(No45 *raiz,
                     long long bloco_inicio,
                     RegistroMemoria *posterior) {
    int achou = 0;

    if (raiz != NULL) {
        for (int i = 0; i < raiz->quantidade; i++) {
            if (raiz->chaves[i].bloco_inicio > bloco_inicio) {
                if (!achou || raiz->chaves[i].bloco_inicio < posterior->bloco_inicio) {
                    *posterior = raiz->chaves[i];
                    achou = 1;
                }
            }

            if (buscar_posterior(raiz->filhos[i], bloco_inicio, posterior)) {
                achou = 1;
            }
        }

        if (buscar_posterior(raiz->filhos[raiz->quantidade],
                             bloco_inicio,
                             posterior)) {
            achou = 1;
        }
    }

    return achou;
}

void remover_chave_do_no(No45 *no, int posicao) {
    for (int i = posicao; i < no->quantidade - 1; i++) {
        no->chaves[i] = no->chaves[i + 1];
    }

    no->quantidade--;
}

RegistroMemoria maior_registro(No45 *raiz) {
    No45 *atual = raiz;

    while (!atual->folha) {
        atual = atual->filhos[atual->quantidade];
    }

    return atual->chaves[atual->quantidade - 1];
}

void emprestar_da_esquerda(No45 *pai, int posicao) {
    No45 *filho = pai->filhos[posicao];
    No45 *irmao = pai->filhos[posicao - 1];

    for (int i = filho->quantidade; i > 0; i--) {
        filho->chaves[i] = filho->chaves[i - 1];
    }

    if (!filho->folha) {
        for (int i = filho->quantidade + 1; i > 0; i--) {
            filho->filhos[i] = filho->filhos[i - 1];
        }

        filho->filhos[0] = irmao->filhos[irmao->quantidade];
        irmao->filhos[irmao->quantidade] = NULL;
    }

    filho->chaves[0] = pai->chaves[posicao - 1];
    pai->chaves[posicao - 1] = irmao->chaves[irmao->quantidade - 1];

    filho->quantidade++;
    irmao->quantidade--;
}

void emprestar_da_direita(No45 *pai, int posicao) {
    No45 *filho = pai->filhos[posicao];
    No45 *irmao = pai->filhos[posicao + 1];

    filho->chaves[filho->quantidade] = pai->chaves[posicao];

    if (!filho->folha) {
        filho->filhos[filho->quantidade + 1] = irmao->filhos[0];
    }

    pai->chaves[posicao] = irmao->chaves[0];

    for (int i = 0; i < irmao->quantidade - 1; i++) {
        irmao->chaves[i] = irmao->chaves[i + 1];
    }

    if (!irmao->folha) {
        for (int i = 0; i < irmao->quantidade; i++) {
            irmao->filhos[i] = irmao->filhos[i + 1];
        }

        irmao->filhos[irmao->quantidade] = NULL;
    }

    filho->quantidade++;
    irmao->quantidade--;
}

void unir_com_direita(No45 *pai, int posicao) {
    No45 *esquerdo = pai->filhos[posicao];
    No45 *direito = pai->filhos[posicao + 1];

    int posicao_insercao = esquerdo->quantidade;

    esquerdo->chaves[posicao_insercao] = pai->chaves[posicao];
    esquerdo->quantidade++;

    for (int i = 0; i < direito->quantidade; i++) {
        esquerdo->chaves[esquerdo->quantidade] = direito->chaves[i];
        esquerdo->quantidade++;
    }

    if (!direito->folha) {
        for (int i = 0; i <= direito->quantidade; i++) {
            esquerdo->filhos[posicao_insercao + 1 + i] = direito->filhos[i];
        }
    }

    for (int i = posicao; i < pai->quantidade - 1; i++) {
        pai->chaves[i] = pai->chaves[i + 1];
    }

    for (int i = posicao + 1; i < pai->quantidade; i++) {
        pai->filhos[i] = pai->filhos[i + 1];
    }

    pai->filhos[pai->quantidade] = NULL;
    pai->quantidade--;

    free(direito);
}

void corrigir_subocupacao(No45 *pai, int posicao) {
    No45 *filho = pai->filhos[posicao];

    if (filho != NULL && filho->quantidade < MIN_CHAVES) {
        if (posicao > 0 && pai->filhos[posicao - 1]->quantidade > MIN_CHAVES) {
            emprestar_da_esquerda(pai, posicao);
        } else if (posicao < pai->quantidade &&
                   pai->filhos[posicao + 1]->quantidade > MIN_CHAVES) {
            emprestar_da_direita(pai, posicao);
        } else if (posicao < pai->quantidade) {
            unir_com_direita(pai, posicao);
        } else {
            unir_com_direita(pai, posicao - 1);
        }
    }
}

void remover_recursivo_45(No45 *no, long long bloco_inicio) {
    int posicao = 0;

    while (posicao < no->quantidade &&
           bloco_inicio > no->chaves[posicao].bloco_inicio) {
        posicao++;
    }

    if (posicao < no->quantidade &&
        bloco_inicio == no->chaves[posicao].bloco_inicio) {

        if (no->folha) {
            remover_chave_do_no(no, posicao);
        } else {
            RegistroMemoria predecessor = maior_registro(no->filhos[posicao]);

            no->chaves[posicao] = predecessor;

            remover_recursivo_45(no->filhos[posicao], predecessor.bloco_inicio);
            corrigir_subocupacao(no, posicao);
        }

    } else if (!no->folha) {
        remover_recursivo_45(no->filhos[posicao], bloco_inicio);
        corrigir_subocupacao(no, posicao);
    }
}

void remover_arvore45(No45 **raiz, long long bloco_inicio) {
    if (*raiz != NULL) {
        remover_recursivo_45(*raiz, bloco_inicio);

        if ((*raiz)->quantidade == 0 && !(*raiz)->folha) {
            No45 *antiga = *raiz;
            *raiz = (*raiz)->filhos[0];
            free(antiga);
        }

        if (*raiz != NULL && (*raiz)->quantidade == 0 && (*raiz)->folha) {
            free(*raiz);
            *raiz = NULL;
        }
    }
}

void alocar_memoria(No45 **raiz) {
    if (*raiz == NULL) {
        printf("Nenhuma memoria cadastrada.\n");
    } else {
        long long quantidade_solicitada = ler_quantidade_blocos_alocacao();

        RegistroMemoria livre;
        int achou_livre = buscar_livre_suficiente(*raiz,
                                                  quantidade_solicitada,
                                                  &livre);

        if (!achou_livre) {
            printf("\nNao existe no livre com blocos suficientes.\n");
        } else {
            long long bloco_inicio_alocado = livre.bloco_inicio;
            long long bloco_fim_alocado = livre.bloco_inicio + quantidade_solicitada - 1;

            RegistroMemoria anterior;
            RegistroMemoria posterior;

            int tem_anterior = buscar_anterior(*raiz, livre.bloco_inicio, &anterior);
            int tem_posterior = buscar_posterior(*raiz, livre.bloco_inicio, &posterior);

            int juntar_anterior = 0;
            int juntar_posterior = 0;

            if (tem_anterior &&
                anterior.situacao == 'O' &&
                anterior.bloco_fim + 1 == livre.bloco_inicio) {
                juntar_anterior = 1;
            }

            if (bloco_fim_alocado == livre.bloco_fim &&
                tem_posterior &&
                posterior.situacao == 'O' &&
                livre.bloco_fim + 1 == posterior.bloco_inicio) {
                juntar_posterior = 1;
            }

            printf("\nNo livre escolhido para alocacao:\n");
            imprimir_registro(livre);

            remover_arvore45(raiz, livre.bloco_inicio);

            if (juntar_anterior) {
                remover_arvore45(raiz, anterior.bloco_inicio);
                bloco_inicio_alocado = anterior.bloco_inicio;
            }

            if (juntar_posterior) {
                remover_arvore45(raiz, posterior.bloco_inicio);
                bloco_fim_alocado = posterior.bloco_fim;
            }

            RegistroMemoria ocupado = criar_registro_por_blocos('O',
                                                                bloco_inicio_alocado,
                                                                bloco_fim_alocado);

            inserir_arvore45(raiz, ocupado);

            if (bloco_fim_alocado < livre.bloco_fim) {
                RegistroMemoria sobra_livre = criar_registro_por_blocos('L',
                                                                        bloco_fim_alocado + 1,
                                                                        livre.bloco_fim);

                inserir_arvore45(raiz, sobra_livre);
            }

            printf("\nMemoria alocada com sucesso.\n");
            printf("Trecho ocupado apos alocacao:\n");
            imprimir_registro(ocupado);
        }
    }
}

/*
    Busca um registro ocupado que contenha completamente
    o intervalo de blocos informado pelo usuário.
*/
int buscar_ocupado_que_contem(No45 *raiz,
                              long long bloco_inicio,
                              long long bloco_fim,
                              RegistroMemoria *encontrado) {
    int achou = 0;
    int i = 0;

    if (raiz != NULL) {
        while (i < raiz->quantidade && !achou) {
            achou = buscar_ocupado_que_contem(raiz->filhos[i],
                                              bloco_inicio,
                                              bloco_fim,
                                              encontrado);

            if (!achou &&
                raiz->chaves[i].situacao == 'O' &&
                raiz->chaves[i].bloco_inicio <= bloco_inicio &&
                raiz->chaves[i].bloco_fim >= bloco_fim) {

                *encontrado = raiz->chaves[i];
                achou = 1;
            }

            i++;
        }

        if (!achou) {
            achou = buscar_ocupado_que_contem(raiz->filhos[raiz->quantidade],
                                              bloco_inicio,
                                              bloco_fim,
                                              encontrado);
        }
    }

    return achou;
}

/*
    Lê um número de bloco válido.
*/
long long ler_bloco(char mensagem[]) {
    long long bloco;
    int valido = 0;

    do {
        printf("%s", mensagem);

        if (scanf("%lld", &bloco) == 1 && bloco >= 0) {
            valido = 1;
        } else {
            printf("Bloco invalido. Digite um valor maior ou igual a zero.\n");
            limpar_buffer();
        }

    } while (!valido);

    limpar_buffer();

    return bloco;
}

/*
    Letra C:
    Libera blocos ocupados informados pelo usuário.

    Casos tratados:
    1. Libera o nó ocupado inteiro.
    2. Libera apenas o começo do nó ocupado.
    3. Libera apenas o final do nó ocupado.
    4. Libera uma parte no meio do nó ocupado.
    5. Concatena com nó livre anterior.
    6. Concatena com nó livre posterior.
*/
void liberar_blocos_memoria(No45 **raiz) {
    if (*raiz == NULL) {
        printf("Nenhuma memoria cadastrada.\n");
    } else {
        long long bloco_inicio_liberar;
        long long bloco_fim_liberar;

        bloco_inicio_liberar = ler_bloco("Informe o bloco inicial que deseja liberar: ");

        do {
            bloco_fim_liberar = ler_bloco("Informe o bloco final que deseja liberar: ");

            if (bloco_fim_liberar < bloco_inicio_liberar) {
                printf("O bloco final nao pode ser menor que o bloco inicial.\n");
            }

        } while (bloco_fim_liberar < bloco_inicio_liberar);

        RegistroMemoria ocupado;

        int achou_ocupado = buscar_ocupado_que_contem(*raiz,
                                                      bloco_inicio_liberar,
                                                      bloco_fim_liberar,
                                                      &ocupado);

        if (!achou_ocupado) {
            printf("\nNao existe um no ocupado que contenha completamente esse intervalo.\n");
        } else {
            RegistroMemoria anterior;
            RegistroMemoria posterior;

            int tem_anterior = buscar_anterior(*raiz,
                                               ocupado.bloco_inicio,
                                               &anterior);

            int tem_posterior = buscar_posterior(*raiz,
                                                 ocupado.bloco_inicio,
                                                 &posterior);

            int juntar_anterior = 0;
            int juntar_posterior = 0;

            if (tem_anterior &&
                anterior.situacao == 'L' &&
                anterior.bloco_fim + 1 == bloco_inicio_liberar) {
                juntar_anterior = 1;
            }

            if (tem_posterior &&
                posterior.situacao == 'L' &&
                bloco_fim_liberar + 1 == posterior.bloco_inicio) {
                juntar_posterior = 1;
            }

            printf("\nNo ocupado encontrado para liberacao:\n");
            imprimir_registro(ocupado);

            /*
                Remove o nó ocupado original.
                Depois serão reinseridas as partes que sobrarem.
            */
            remover_arvore45(raiz, ocupado.bloco_inicio);

            /*
                Se existir parte ocupada antes do trecho liberado,
                ela continua ocupada.
            */
            if (ocupado.bloco_inicio < bloco_inicio_liberar) {
                RegistroMemoria sobra_ocupada_esquerda =
                    criar_registro_por_blocos('O',
                                              ocupado.bloco_inicio,
                                              bloco_inicio_liberar - 1);

                inserir_arvore45(raiz, sobra_ocupada_esquerda);
            }

            /*
                Se existir parte ocupada depois do trecho liberado,
                ela continua ocupada.
            */
            if (bloco_fim_liberar < ocupado.bloco_fim) {
                RegistroMemoria sobra_ocupada_direita =
                    criar_registro_por_blocos('O',
                                              bloco_fim_liberar + 1,
                                              ocupado.bloco_fim);

                inserir_arvore45(raiz, sobra_ocupada_direita);
            }

            /*
                Monta o novo trecho livre.
                Ele pode aumentar caso exista livre adjacente.
            */
            long long bloco_inicio_livre = bloco_inicio_liberar;
            long long bloco_fim_livre = bloco_fim_liberar;

            if (juntar_anterior) {
                remover_arvore45(raiz, anterior.bloco_inicio);
                bloco_inicio_livre = anterior.bloco_inicio;
            }

            if (juntar_posterior) {
                remover_arvore45(raiz, posterior.bloco_inicio);
                bloco_fim_livre = posterior.bloco_fim;
            }

            RegistroMemoria livre =
                criar_registro_por_blocos('L',
                                          bloco_inicio_livre,
                                          bloco_fim_livre);

            inserir_arvore45(raiz, livre);

            printf("\nBlocos liberados com sucesso.\n");
            printf("Trecho livre apos liberacao:\n");
            imprimir_registro(livre);
        }
    }
}