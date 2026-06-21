# Tabela Hash com Método Quadrático (Meio do Quadrado) e Tratamento de Colisões

Implementação em C de uma **tabela hash** (endereçamento aberto) que usa uma combinação de **extração de dígitos** e o **método do meio do quadrado** (*mid-square method*) para calcular a posição de cada chave, com tratamento de colisões por uma fórmula de rehash misturada com aleatoriedade. O programa imprime, passo a passo, todo o cálculo do hash e da resolução de colisões — é uma implementação didática, pensada para visualizar o funcionamento interno do algoritmo.

## Estrutura dos arquivos

| Arquivo | Descrição |
|---|---|
| `hash.h` | Cabeçalho com a struct `Hash` e os protótipos de todas as funções. |
| `hash.c` | Implementação da função hash, do rehash, da inserção com tratamento de colisões, exibição da tabela e cálculo de densidade. |
| `main.c` | Ponto de entrada: lê do usuário o tamanho da tabela, a quantidade de chaves e cada chave, insere todas e exibe o resultado final. |

## Estrutura de dados

```c
typedef struct {
    int *tabela;     // vetor que guarda as chaves (-1 = posição vazia)
    int tamanho;      // tamanho da tabela
    int quantidade;   // quantidade de chaves inseridas
    int colisoes;     // contador de colisões ocorridas
} Hash;
```

A tabela é um vetor de inteiros alocado dinamicamente (`malloc`), inicializado com `-1` em todas as posições para indicar "vazio".

## Como a função hash é calculada

O cálculo da posição de uma chave passa por três etapas, todas impressas no terminal pela função `funcao_hash`:

1. **Extração de dígitos** (`extrair_digitos`): a partir da chave, descarta-se o último dígito (`chave / 10`) e em seguida pega-se os 3 dígitos seguintes (`% 1000`) — ou seja, o 2º, 3º e 4º dígitos da chave (contados da direita para a esquerda).
   - Exemplo: chave `12345` → `12345 / 10 = 1234` → `1234 % 1000 = 234`.

2. **Método do meio do quadrado** (`metodo_quadratico`): eleva-se o valor obtido ao quadrado, pega-se os **4 últimos dígitos** desse quadrado (`% 10000`) e, em seguida, os **3 dígitos do meio** desses 4 (`/ 10 % 1000`).
   - Exemplo: `234² = 54756` → 4 últimos dígitos = `4756` → dígitos do meio = `475`.

3. **Módulo pelo tamanho da tabela**: o valor final é reduzido ao intervalo da tabela com `% tamanho`, definindo a posição de inserção.
   - Exemplo: `475 % 10 = 5` → a chave `12345` vai para a posição `5`.

## Tratamento de colisões (`rehash`)

Quando a posição calculada já está ocupada, a função `rehash` calcula uma nova posição combinando uma fórmula linear com um componente aleatório:

```c
nova = (A * endereco + C) % tamanho;   // A = 3, C = -1
nova = (nova + rand()) % tamanho;      // soma de um valor aleatório
```

O processo se repete (somando uma nova chamada de `rand()` a cada colisão) até encontrar uma posição vazia **ou** até a posição calculada coincidir novamente com a posição inicial da busca — caso em que a chave é **inserida sobrescrevendo o que já estava lá**, encerrando a busca por aquela chave.

## Como compilar e executar

Requer apenas um compilador C (`gcc` ou similar).

```bash
gcc -Wall -o hashprog main.c hash.c
./hashprog
```

O programa pede, na ordem:
1. O tamanho da tabela (`> 0`);
2. A quantidade de chaves a inserir (`> 0`);
3. Cada chave, uma a uma (apenas valores `> 0` são aceitos).

Ao final, exibe a tabela completa, o total de colisões e a densidade de ocupação (`quantidade / tamanho`).

## Principais funções (resumo)

| Função | Papel |
|---|---|
| `inicializar` | Aloca a tabela, marca todas as posições como vazias (`-1`) e inicializa o gerador de números aleatórios (`srand`). |
| `extrair_digitos` | Extrai o 2º, 3º e 4º dígitos da chave. |
| `metodo_quadratico` | Aplica o método do meio do quadrado sobre o valor extraído. |
| `funcao_hash` | Combina as duas etapas acima e aplica o módulo pelo tamanho da tabela, imprimindo cada passo. |
| `rehash` | Calcula uma nova posição em caso de colisão, combinando uma fórmula linear com aleatoriedade. |
| `inserir` | Insere uma chave na tabela, tratando colisões sucessivas via `rehash`. |
| `exibir` | Imprime o conteúdo completo da tabela. |
| `densidade` | Calcula a taxa de ocupação da tabela (`quantidade / tamanho`). |
| `liberar` | Libera a memória alocada para a tabela. |

## Observações e pontos de atenção

- **Critério de parada do rehash pode sobrescrever posições ocupadas mesmo com vagas livres na tabela.** Como a busca só termina ao achar uma posição vazia *ou* ao recalcular, por acaso, a mesma posição inicial, é possível (e foi reproduzido em teste) que a chave sobrescreva uma posição já ocupada mesmo havendo várias posições vazias na tabela. Exemplo observado:
  ```
  --- Processando chave: 13579 ---
  Hash (mod 10): 4
  Colisao na posicao: 4
  Nova posicao (rehash): 4
  Sobrescrevendo na posicao: 4
  ```
  Nesse teste, a tabela tinha 6 posições vazias no momento da inserção, mas a chave `13579` sobrescreveu a posição `4` (que já tinha a chave `12345`... na verdade outra chave) simplesmente porque o rehash aleatório devolveu, por coincidência, a própria posição inicial da colisão.
- **Aleatoriedade no rehash torna o resultado não determinístico.** Como `rehash` usa `rand()` e a semente é `time(NULL)`, a mesma sequência de chaves pode gerar tabelas finais diferentes (e números diferentes de colisões) em execuções distintas.
- **Sem redimensionamento.** O tamanho da tabela é fixo, definido uma única vez no início; não há expansão automática caso a tabela fique cheia ou muito densa.
- **Sem limite superior de chave.** O `main.c` só valida que a chave seja maior que zero; chaves com poucos dígitos (ex.: `5`, `42`) ainda passam pela extração de dígitos normalmente, mas resultam em valores de hash menos "espalhados" (já que `extrair_digitos` depende da chave ter dígitos suficientes nas posições 2ª a 4ª).
- O programa não trata entradas não numéricas no `scanf`.