# Torre de Hanói — Solução via Grafo de Estados (Lista de Adjacência) e Dijkstra

Implementação em C do problema da Torre de Hanói com **5 discos e 3 pinos**, que resolve o problema de uma forma pouco usual: em vez do algoritmo recursivo clássico, o programa modela **todos os estados possíveis do jogo como um grafo** (representado por **lista de adjacência**) e usa o **algoritmo de Dijkstra** para encontrar o caminho de menor custo (menor número de movimentos) entre um estado inicial e um estado final quaisquer.

## Como funciona

### 1. Representação de um estado
Cada estado do jogo é representado por um vetor de 5 posições, uma para cada disco:

```
discos[0] = pino do menor disco
discos[1..3] = pinos dos discos intermediários
discos[4] = pino do maior disco
```

Cada posição guarda um valor de **1 a 3**, indicando em qual pino aquele disco está. Exemplo: `[1,1,1,1,1]` significa todos os discos no pino 1; `[3,3,3,3,3]` significa todos no pino 3.

### 2. Geração de todos os estados possíveis
Com 5 discos e 3 pinos, existem `3^5 = 243` combinações possíveis. A função `gerarEstados` gera todas elas (sem se preocupar, nesse momento, se o estado é fisicamente alcançável — isso é tratado depois pelas regras de movimento).

### 3. Regras de movimento válido
Um movimento entre dois estados só é válido se:
- **Apenas um disco** muda de pino (`discoMovido`);
- O disco movido **está no topo** do seu pino de origem, ou seja, não há disco menor sobre ele (`discoNoTopo`);
- O pino de destino **não tem um disco menor** no topo, isto é, o disco só pode ir para um pino vazio ou sobre um disco maior (`destinoValido`).

Essas regras são combinadas em `movimentoValido`.

### 4. Grafo de estados como lista de adjacência
Em vez de uma matriz `243 x 243`, o grafo é representado pela struct `Grafo`, que guarda um vetor de 243 **listas ligadas** (`listas[ESTADOS]`), uma para cada estado. Cada nó da lista (`No`) aponta para o índice de um estado vizinho alcançável com um único movimento válido:

```c
struct no {
  int destino;
  No *prox;
};

struct grafo {
  No *listas[ESTADOS];
};
```

- `inicializarGrafo` zera todas as listas.
- `adicionarAresta` insere um vizinho no início da lista de um estado (inserção em O(1)).
- `criarListaAdjacencia` percorre todos os pares de estados e, para cada movimento válido, adiciona uma aresta no grafo.
- `destruirGrafo` libera todos os nós de todas as listas, e por fim a struct do grafo.
- `mostrarVizinhos` imprime os estados alcançáveis a partir de um estado dado (função de depuração/visualização).

Essa abordagem é mais econômica em memória do que a matriz de adjacência quando o grafo é esparso (cada estado tem poucos vizinhos, em geral entre 2 e 4 movimentos possíveis), evitando armazenar os milhares de zeros que existiriam em uma matriz `243 x 243`.

### 5. Caminho mínimo com Dijkstra
A função `dijkstra` recebe o grafo (lista de adjacência) e percorre, a partir do estado de origem, os vizinhos de cada estado visitado (em vez de varrer uma linha inteira da matriz, percorre apenas a lista ligada daquele estado) até calcular a menor distância (número mínimo de movimentos) até o estado de destino. A função `mostrarCaminho` reconstrói e imprime essa sequência de estados, recursivamente, do início ao fim.

> Para o caso clássico (todos os discos do pino 1 para o pino 3), o programa encontra corretamente o resultado ótimo de **31 movimentos** (`2^5 - 1`), confirmando que o algoritmo está correto mesmo usando uma representação de grafo diferente da matriz de adjacência.

## Estrutura dos arquivos

| Arquivo | Descrição |
|---|---|
| `hanoi.h` | Cabeçalho com a definição de constantes (`DISCOS`, `ESTADOS`), os tipos `Estado`, `No` e `Grafo`, e os protótipos de todas as funções. |
| `hanoi.c` | Implementação de toda a lógica: geração de estados, validação de movimentos, construção do grafo (lista de adjacência), Dijkstra e interface de menu via terminal. |
| `main.c` | Ponto de entrada do programa; apenas chama `executarPrograma()`. |

## Funcionalidades do programa

Ao executar, o programa exibe um menu no terminal:

```
===== TORRE DE HANOI =====
1 - Executar exemplo automatico
2 - Informar estado inicial e final
0 - Sair
```

- **Opção 1 — Exemplo automático**: resolve o problema clássico, do estado `[1,1,1,1,1]` (todos os discos no pino 1) até `[3,3,3,3,3]` (todos no pino 3).
- **Opção 2 — Manual**: permite ao usuário digitar, disco a disco, o pino de cada disco para o estado inicial e para o estado final (valores entre 1 e 3). O programa valida os estados antes de buscar a solução.
- **Opção 0 — Sair**: encerra o programa.

Em ambos os casos, o programa exibe:
- Os índices dos estados inicial e final dentro da lista de 243 estados;
- O número mínimo de movimentos necessários;
- O caminho completo, estado a estado, do início ao fim;
- O tempo de execução do cálculo (construção do grafo + Dijkstra).

## Como compilar e executar

Requer apenas um compilador C (`gcc` ou similar).

```bash
gcc -Wall -o hanoi main.c hanoi.c
./hanoi
```

## Principais funções (resumo)

| Função | Papel |
|---|---|
| `gerarEstados` | Gera os 243 estados possíveis. |
| `discoMovido` / `movimentoValido` | Verificam se a transição entre dois estados é um movimento válido de um único disco. |
| `inicializarGrafo` / `adicionarAresta` / `criarListaAdjacencia` | Constroem o grafo de estados como lista de adjacência. |
| `destruirGrafo` | Libera toda a memória alocada para o grafo (nós e listas). |
| `mostrarVizinhos` | Mostra os estados vizinhos de um estado específico (depuração). |
| `dijkstra` / `menorDistancia` / `mostrarCaminho` | Implementam o algoritmo de caminho mínimo e a reconstrução da rota. |
| `buscarEstado` / `estadosIguais` / `estadoValido` | Utilitários de busca e validação de estados. |
| `executarPrograma` / `executarAutomatico` / `executarManual` / `resolverProblema` | Controlam o fluxo de interação com o usuário via menu. |

## Observações

- A troca da matriz de adjacência pela lista de adjacência reduz o uso de memória (não há mais alocação de uma matriz `243x243` cheia de zeros), às custas de uma busca por vizinhos ligeiramente mais lenta no pior caso (percorrer uma lista ligada em vez de acessar diretamente uma posição da matriz). Para um grafo com apenas 243 estados, essa diferença é imperceptível na prática.
- A abordagem por grafo + Dijkstra resolve o problema **entre dois estados quaisquer** (não apenas do "tudo no pino 1" para "tudo no pino 3"), o que a recursão tradicional da Torre de Hanói não faz de forma direta.
- O projeto não possui tratamento de erro para entradas não numéricas no `scanf` (entradas inválidas podem causar comportamento inesperado no menu).