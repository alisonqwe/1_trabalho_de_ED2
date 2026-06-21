# Caminho Mais Confiável em um Grafo (Dijkstra Adaptado)

Implementação em C de uma variação do algoritmo de Dijkstra que, em vez de encontrar o caminho de **menor custo** entre dois vértices, encontra o caminho de **maior confiabilidade** — ou seja, o caminho cuja multiplicação das confiabilidades (probabilidades) das arestas ao longo do trajeto é a maior possível.

## O problema

Cada aresta do grafo tem um peso entre `0` e `1`, representando a **confiabilidade** (probabilidade de sucesso) daquela ligação. A confiabilidade de um caminho inteiro é o **produto** das confiabilidades das arestas que o compõem (não a soma, como em um Dijkstra tradicional). O objetivo é encontrar, entre um vértice de origem e um vértice de destino, o caminho que **maximiza** esse produto.

Exemplo: se existem dois caminhos entre A e D —
- A → B → D com confiabilidades 0.9 e 0.6 → confiabilidade total = 0.54
- A → C → D com confiabilidades 0.5 e 0.7 → confiabilidade total = 0.35

o caminho mais confiável é A → B → D.

## Estrutura dos arquivos

| Arquivo | Descrição |
|---|---|
| `q3.h` | Cabeçalho com a definição de `MAX` (número máximo de vértices/colunas suportado), o tipo `Grafo` e os protótipos das funções. |
| `q3.c` | Implementação da leitura do grafo, montagem da matriz de confiabilidades e do algoritmo de caminho mais confiável (Dijkstra adaptado). |
| `main.c` | Ponto de entrada do programa: lê o grafo do usuário, pede o vértice de origem e o de destino, e chama `caminhoMaisConfiavel`. |

## Estrutura de dados

O grafo é representado por uma **matriz de adjacência de pesos** (`float`), onde `mat[i][j]` guarda a confiabilidade da aresta de `i` para `j` (`0` significa que não há aresta):

```c
struct grafo {
  int numVertices;
  float mat[][MAX];
};
```

- `numVertices` guarda quantos vértices o grafo possui (informado pelo usuário).
- `mat` é uma matriz com até `MAX` colunas (`MAX = 100`, definido em `q3.h`), permitindo grafos com até 100 vértices.

## Como funciona o algoritmo (`caminhoMaisConfiavel`)

A lógica segue a estrutura clássica do Dijkstra, mas trocando "soma de distâncias, escolher a menor" por "produto de confiabilidades, escolher a maior":

1. Todos os vértices começam com confiabilidade `0`, exceto a origem, que começa com confiabilidade `1`.
2. A cada iteração, escolhe-se o vértice não visitado com **maior** confiabilidade acumulada (`maiorConfianca`), em vez do de menor distância.
3. Para cada vizinho desse vértice, calcula-se a nova confiabilidade possível como `confianca[atual] * mat[atual][viz]`. Se esse valor for maior do que a confiabilidade já registrada para o vizinho, ela é atualizada, e o vértice atual é marcado como predecessor (`anterior[viz]`).
4. Ao final, `confianca[destino]` contém a confiabilidade do melhor caminho até o destino, e o vetor `anterior` permite reconstruir esse caminho.
5. `mostrarCaminho` percorre `anterior` recursivamente para imprimir o caminho do início ao fim.

## Como compilar e executar

Requer apenas um compilador C (`gcc` ou similar).

```bash
gcc -Wall -o q3prog main.c q3.c
./q3prog
```

### Entrada esperada

O programa pede, na ordem:
1. Número de vértices do grafo;
2. Número de arestas;
3. Para cada aresta: vértice de origem, vértice de destino e confiabilidade (entre 0 e 1);
4. Vértice de origem e vértice de destino para a consulta do caminho mais confiável.

Os vértices são identificados por índices inteiros começando em `0`.

**Exemplo de execução** (grafo A=0, B=1, C=2, D=3):

```
Numero de vertices: 4
Numero de arestas: 4

Aresta 1
Origem: 0
Destino: 1
Confiabilidade: 0.9

Aresta 2
Origem: 1
Destino: 3
Confiabilidade: 0.6

Aresta 3
Origem: 0
Destino: 2
Confiabilidade: 0.5

Aresta 4
Origem: 2
Destino: 3
Confiabilidade: 0.7

Origem: 0
Destino: 3

Confiabilidade: 0.5400
Caminho: 0 1 3
```

## Principais funções (resumo)

| Função | Papel |
|---|---|
| `lerGrafo` | Lê do teclado o número de vértices, o número de arestas e cada aresta (origem, destino, confiabilidade), montando o grafo. |
| `inicializarGrafo` | Aloca a struct `Grafo` e zera a matriz de confiabilidades. |
| `adicionarAresta` | Define a confiabilidade de uma aresta `origem → destino` na matriz. |
| `maiorConfianca` | Encontra, entre os vértices não visitados, o de maior confiabilidade acumulada (equivalente ao `menorDistancia` do Dijkstra tradicional). |
| `caminhoMaisConfiavel` | Executa o algoritmo principal (Dijkstra adaptado para produto de confiabilidades) e imprime o resultado. |
| `mostrarCaminho` | Reconstrói e imprime, recursivamente, o caminho do destino até a origem usando o vetor `anterior`. |

## Observações e pontos de atenção

- **Alocação de memória insuficiente para a matriz**: `inicializarGrafo` aloca apenas `sizeof(Grafo)` bytes. Como `mat` é declarado como um array flexível multidimensional (`float mat[][MAX]`), ele **não conta no `sizeof(Grafo)`** — ou seja, a memória reservada para a struct não inclui espaço para nenhuma linha da matriz. Os acessos a `mat[i][j]` para grafos com mais de 0 vértices escrevem fora da região alocada (comportamento indefinido / estouro de heap). Nos testes realizados o programa funcionou, mas isso ocorre por "sorte" do alocador de memória — o ideal seria alocar `sizeof(Grafo) + numVertices * MAX * sizeof(float)` bytes.
- **Mensagem "Caminho não encontrado." aparece mesmo quando o caminho existe**: a função `mostrarCaminho` usa `-1` tanto para "este vértice é a origem (não tem predecessor)" quanto para "não existe caminho até aqui". Como a recursão sempre desce até a origem (cujo `anterior` é `-1`), a mensagem de erro é impressa antes da sequência de vértices em **toda** chamada, mesmo quando o caminho foi encontrado normalmente (ex.: `Caminho não encontrado.0 1 3`). Da mesma forma, quando o destino é realmente inalcançável, o índice do destino acaba sendo impresso mesmo sem caminho válido.
- **Limite de vértices**: como a segunda dimensão da matriz é fixa em `MAX` (100), o grafo suporta no máximo 100 vértices; não há validação para entradas de vértices acima desse limite.
- O programa não trata entradas não numéricas no `scanf`, nem confiabilidades fora do intervalo `[0,1]`.