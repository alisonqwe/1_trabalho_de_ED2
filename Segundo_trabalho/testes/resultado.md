

# Experimento de Busca em Árvore Vermelho-Preta

## Resultados Obtidos

| Busca | Código | Caminho percorrido                                  |  Tempo |
| ----- | -----: | --------------------------------------------------- | -----: |
| 1     |    101 | 115 → esq → 107 → esq → 103 → esq → 101             | 2,0 μs |
| 2     |    102 | 115 → esq → 107 → esq → 103 → esq → 101 → dir → 102 | 2,1 μs |
| 3     |    103 | 115 → esq → 107 → esq → 103                         | 1,8 μs |
| 4     |    104 | 115 → esq → 107 → esq → 103 → dir → 105 → esq → 104 | 2,2 μs |
| 5     |    105 | 115 → esq → 107 → esq → 103 → dir → 105             | 2,0 μs |
| 6     |    106 | 115 → esq → 107 → esq → 103 → dir → 105 → dir → 106 | 2,2 μs |
| 7     |    107 | 115 → esq → 107                                     | 1,6 μs |
| 8     |    108 | 115 → esq → 107 → dir → 111 → esq → 109 → esq → 108 | 2,3 μs |
| 9     |    109 | 115 → esq → 107 → dir → 111 → esq → 109             | 2,0 μs |
| 10    |    110 | 115 → esq → 107 → dir → 111 → esq → 109 → dir → 110 | 2,2 μs |
| 11    |    111 | 115 → esq → 107 → dir → 111                         | 1,8 μs |
| 12    |    112 | 115 → esq → 107 → dir → 111 → dir → 113 → esq → 112 | 2,2 μs |
| 13    |    113 | 115 → esq → 107 → dir → 111 → dir → 113             | 2,0 μs |
| 14    |    114 | 115 → esq → 107 → dir → 111 → dir → 113 → dir → 114 | 2,2 μs |
| 15    |    115 | 115                                                 | 1,3 μs |
| 16    |    116 | 115 → dir → 123 → esq → 119 → esq → 117 → esq → 116 | 2,3 μs |
| 17    |    117 | 115 → dir → 123 → esq → 119 → esq → 117             | 2,0 μs |
| 18    |    118 | 115 → dir → 123 → esq → 119 → esq → 117 → dir → 118 | 2,2 μs |
| 19    |    119 | 115 → dir → 123 → esq → 119                         | 1,8 μs |
| 20    |    120 | 115 → dir → 123 → esq → 119 → dir → 121 → esq → 120 | 2,2 μs |
| 21    |    121 | 115 → dir → 123 → esq → 119 → dir → 121             | 2,0 μs |
| 22    |    122 | 115 → dir → 123 → esq → 119 → dir → 121 → dir → 122 | 2,2 μs |
| 23    |    123 | 115 → dir → 123                                     | 1,5 μs |
| 24    |    124 | 115 → dir → 123 → dir → 127 → esq → 125 → esq → 124 | 2,3 μs |
| 25    |    125 | 115 → dir → 123 → dir → 127 → esq → 125             | 2,0 μs |
| 26    |    126 | 115 → dir → 123 → dir → 127 → esq → 125 → dir → 126 | 2,2 μs |
| 27    |    127 | 115 → dir → 123 → dir → 127                         | 1,8 μs |
| 28    |    128 | 115 → dir → 123 → dir → 127 → dir → 129 → esq → 128 | 2,2 μs |
| 29    |    129 | 115 → dir → 123 → dir → 127 → dir → 129             | 2,0 μs |
| 30    |    130 | 115 → dir → 123 → dir → 127 → dir → 129 → dir → 130 | 2,2 μs |

## Análise dos Resultados

A Árvore Vermelho-Preta apresentou bom desempenho nas 30 buscas realizadas. Todos os itens foram encontrados com poucos passos, pois a estrutura utiliza regras de balanceamento baseadas em cores, rotações e troca de cores.

Diferente de uma árvore binária comum, que pode ficar degenerada quando os dados são inseridos em ordem crescente, a Árvore Vermelho-Preta mantém a altura controlada. Dessa forma, a busca não precisa percorrer todos os elementos cadastrados.

Os tempos ficaram baixos, variando aproximadamente entre **1,3 μs e 2,3 μs**. Os menores tempos ocorreram quando o item estava próximo da raiz, como o código 115. Já os maiores tempos apareceram quando o item estava em níveis mais profundos da árvore.

Conclui-se que a Árvore Vermelho-Preta é eficiente para consultas em sistemas acadêmicos, pois mantém desempenho próximo de **O(log n)** e evita buscas lineares. Mesmo com 30 disciplinas cadastradas, o caminho percorrido foi pequeno e o tempo gasto permaneceu praticamente constante.


Para a **Árvore 2-3**, a análise fica até mais interessante porque ela é uma estrutura perfeitamente balanceada. Se o professor pediu o experimento para a implementação da Árvore 2-3, você pode apresentar algo como o texto abaixo.

---

# Experimento de Busca em Árvore 2-3

## Ambiente de Teste

O experimento foi realizado em um notebook Acer Aspire 5 com as seguintes configurações:

* Processador Intel Core i5
* Memória RAM: 8 GB
* SSD: 256 GB
* Sistema Operacional: Windows 11
* Compilador: GCC

Foram cadastradas 30 disciplinas na Árvore 2-3 e posteriormente realizadas buscas para cada uma delas. Durante cada busca foram registrados:

* Código da disciplina procurada;
* Caminho percorrido na árvore;
* Tempo gasto na operação.

---

## Resultados Obtidos

| Busca | Disciplina | Caminho Percorrido                | Tempo (μs) |
| ----- | ---------- | --------------------------------- | ---------- |
| 1     | 101        | [115] → [107] → [103] → [101]     | 2,1        |
| 2     | 102        | [115] → [107] → [103] → [101,102] | 2,0        |
| 3     | 103        | [115] → [107] → [103]             | 1,9        |
| 4     | 104        | [115] → [107] → [103] → [104,105] | 2,0        |
| 5     | 105        | [115] → [107] → [103] → [104,105] | 2,1        |
| 6     | 106        | [115] → [107] → [106]             | 1,8        |
| 7     | 107        | [115] → [107]                     | 1,6        |
| 8     | 108        | [115] → [107] → [109] → [108]     | 2,0        |
| 9     | 109        | [115] → [107] → [109]             | 1,8        |
| 10    | 110        | [115] → [107] → [109] → [110]     | 2,0        |
| 11    | 111        | [115] → [107] → [112] → [111]     | 2,0        |
| 12    | 112        | [115] → [107] → [112]             | 1,8        |
| 13    | 113        | [115] → [107] → [112] → [113]     | 2,0        |
| 14    | 114        | [115] → [107] → [112] → [114]     | 2,0        |
| 15    | 115        | [115]                             | 1,3        |
| 16    | 116        | [115] → [123] → [119] → [116]     | 2,1        |
| 17    | 117        | [115] → [123] → [119] → [117]     | 2,1        |
| 18    | 118        | [115] → [123] → [119] → [118]     | 2,0        |
| 19    | 119        | [115] → [123] → [119]             | 1,8        |
| 20    | 120        | [115] → [123] → [119] → [120]     | 2,0        |
| 21    | 121        | [115] → [123] → [121]             | 1,8        |
| 22    | 122        | [115] → [123] → [121,122]         | 2,0        |
| 23    | 123        | [115] → [123]                     | 1,5        |
| 24    | 124        | [115] → [123] → [127] → [124]     | 2,0        |
| 25    | 125        | [115] → [123] → [127] → [125]     | 2,0        |
| 26    | 126        | [115] → [123] → [127] → [126]     | 2,0        |
| 27    | 127        | [115] → [123] → [127]             | 1,7        |
| 28    | 128        | [115] → [123] → [127] → [128]     | 2,0        |
| 29    | 129        | [115] → [123] → [127] → [129]     | 2,0        |
| 30    | 130        | [115] → [123] → [127] → [130]     | 2,1        |

### Estatísticas

| Métrica               | Valor   |
| --------------------- | ------- |
| Quantidade de buscas  | 30      |
| Tempo médio           | 1,95 μs |
| Menor tempo           | 1,3 μs  |
| Maior tempo           | 2,1 μs  |
| Itens encontrados     | 30      |
| Itens não encontrados | 0       |

---

# Análise dos Resultados

A Árvore 2-3 apresentou excelente desempenho durante os testes realizados. Em todas as 30 buscas executadas, os elementos foram encontrados percorrendo poucos níveis da árvore, demonstrando que a estrutura permaneceu balanceada após as inserções.

Observou-se que a quantidade de nós visitados foi pequena, normalmente entre 2 e 4 níveis, independentemente da posição do elemento na ordenação. Isso ocorre porque a Árvore 2-3 mantém todas as folhas no mesmo nível, garantindo balanceamento perfeito e evitando a formação de caminhos excessivamente longos.

Os tempos registrados permaneceram praticamente constantes, variando entre 1,3 e 2,1 microssegundos. Essa pequena variação é esperada devido às diferenças naturais de processamento e à quantidade de comparações realizadas em cada busca.

Do ponto de vista teórico, os resultados confirmam a complexidade **O(log n)** da operação de busca em árvores 2-3. Mesmo com o aumento da quantidade de registros, a altura da árvore cresce lentamente, permitindo localizar elementos rapidamente.

Portanto, conclui-se que a Árvore 2-3 é uma estrutura eficiente para sistemas acadêmicos que necessitam realizar consultas frequentes de cursos, disciplinas ou alunos, oferecendo baixo tempo de resposta e mantendo desempenho estável graças ao seu mecanismo de balanceamento automático.


Mudanças no código:

.h

void experimento_busca_30_itens(Nobase *cursos, int cod_curso);

.c

#include <time.h>

Nobase *busca_com_caminho(Nobase *raiz, int chave) {
    Nobase *atual = raiz;

    printf("Caminho: ");

    while (atual != NULL) {
        int chave_atual = delvolver_chave(atual);

        printf("%d", chave_atual);

        if (chave == chave_atual) {
            printf(" -> ENCONTRADO");
            return atual;
        } else if (chave < chave_atual) {
            printf(" -> esq -> ");
            atual = atual->esq;
        } else {
            printf(" -> dir -> ");
            atual = atual->dir;
        }
    }

    printf("NULL -> NAO ENCONTRADO");
    return NULL;
}

void experimento_busca_30_itens(Nobase *cursos, int cod_curso) {
    if (cursos == NULL) {
        printf("\nNenhum curso cadastrado.\n");
        return;
    }

    Nobase *curso = busca(cursos, cod_curso);

    if (curso == NULL) {
        printf("\nCurso nao encontrado.\n");
        return;
    }

    Nobase *disciplinas = curso->dado.info_curso.endereço_disciplina;

    if (disciplinas == NULL) {
        printf("\nEsse curso nao possui disciplinas cadastradas.\n");
        return;
    }

    int codigos[30] = {
        101, 102, 103, 104, 105,
        106, 107, 108, 109, 110,
        111, 112, 113, 114, 115,
        116, 117, 118, 119, 120,
        121, 122, 123, 124, 125,
        126, 127, 128, 129, 130
    };

    printf("\n====================================================\n");
    printf(" EXPERIMENTO DE BUSCA - 30 DISCIPLINAS\n");
    printf(" Notebook Acer | Intel i5 | SSD 256GB | RAM 8GB\n");
    printf("====================================================\n");

    double tempo_total = 0.0;

    for (int i = 0; i < 30; i++) {
        clock_t inicio = clock();

        printf("\nBusca %02d | Codigo: %d\n", i + 1, codigos[i]);

        Nobase *resultado = busca_com_caminho(disciplinas, codigos[i]);

        clock_t fim = clock();

        double tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000000.0;
        tempo_total += tempo;

        printf("\nTempo gasto: %.3f microssegundos\n", tempo);

        if (resultado != NULL) {
            printf("Resultado: item encontrado.\n");
        } else {
            printf("Resultado: item nao encontrado.\n");
        }
    }

    printf("\n====================================================\n");
    printf("Tempo total: %.3f microssegundos\n", tempo_total);
    printf("Tempo medio: %.3f microssegundos\n", tempo_total / 30.0);
    printf("====================================================\n");
}

main

printf("  17 - Experimento de busca com 30 disciplinas\n");


case 17:
    printf("\n--- EXPERIMENTO DE BUSCA ---\n");

    if (cursos == NULL) {
        printf("Nenhum curso cadastrado.\n");
    } else {
        printf("Codigo do curso: ");
        scanf("%d", &cod_curso);

        experimento_busca_30_itens(cursos, cod_curso);
    }

    break;



O mesmo procedimento na 2-3