# GERENCIADOR DE MEMÓRIA UTILIZANDO ÁRVORE 4-5

## Descrição do Problema

Este projeto implementa um simulador de gerenciamento de memória baseado em uma Árvore 4-5, onde a memória é dividida em blocos lógicos de 1 MB (1.048.576 bytes).

Cada nó representa uma região contínua da memória e armazena as seguintes informações:

* Situação do nó:

  * **L** = Livre
  * **O** = Ocupado
* Número do bloco inicial
* Número do bloco final
* Endereço inicial
* Endereço final

O sistema permite:

* Cadastro da estrutura inicial da memória.
* Alocação de blocos de memória.
* Liberação de blocos de memória.
* Concatenação automática de regiões adjacentes do mesmo tipo.
* Divisão automática de regiões quando necessário.

---

# Estrutura do Projeto

```
Projeto/
│
├── memoria45.h
├── memoria45.c
├── main.c
└── README.md
```

## Arquivos

### memoria45.h

Contém:

* Definição das estruturas de dados.
* Definição das constantes.
* Protótipos das funções.

### memoria45.c

Contém toda a implementação da lógica do sistema.

As funções estão organizadas em três grupos:

* Letra A – Cadastro da Árvore
* Letra B – Alocação de Memória
* Letra C – Liberação de Memória

### main.c

Responsável por:

* Exibir o menu principal.
* Receber dados do usuário.
* Chamar as funções implementadas em gerenciador.c.

---

# Estrutura dos Nós

Cada nó da memória possui os seguintes campos:

```c
typedef struct NoMemoria {
    Situacao situacao;

    int blocoInicial;
    int blocoFinal;

    long long enderecoInicial;
    long long enderecoFinal;

    struct NoMemoria *anterior;
    struct NoMemoria *proximo;

} NoMemoria;
```

### Exemplo

| Situação | Bloco Inicial | Bloco Final |
| -------- | ------------- | ----------- |
| Livre    | 0             | 9           |
| Ocupado  | 10            | 19          |
| Livre    | 20            | 29          |

---

# LETRA A – Cadastro da Árvore

## Objetivo

Cadastrar a estrutura inicial da memória.

## Funcionamento

O usuário informa:

1. Situação do primeiro nó:

   * L (Livre)
   * O (Ocupado)

2. Endereço inicial do primeiro nó.

3. Endereço final do primeiro nó.

Após isso:

* O sistema alterna automaticamente a situação dos próximos nós.
* O usuário informa apenas o endereço final.
* O endereço inicial do próximo nó é calculado automaticamente.
* O cadastro termina quando for alcançado o último endereço da memória.

---

## Exemplo

Memória com 30 blocos.

```
Primeiro nó:
L
Endereço inicial: 0
Endereço final: 10485759
```

Resultado:

```
Nó 1 -> Livre
Nó 2 -> Ocupado
Nó 3 -> Livre
Nó 4 -> Ocupado
...
```

---

# LETRA B – Alocação de Memória

## Objetivo

Reservar uma quantidade específica de blocos.

## Funcionamento

O usuário informa:

```
Quantidade de blocos desejada
```

O sistema:

1. Procura o primeiro nó livre capaz de atender a solicitação.
2. Marca a região como ocupada.
3. Atualiza a estrutura da memória.

---

## Caso 1 – Alocação Exata

Antes:

```
[Livre]
Blocos: 20 até 29
```

Solicitação:

```
10 blocos
```

Depois:

```
[Ocupado]
Blocos: 20 até 29
```

---

## Caso 2 – Divisão do Nó

Antes:

```
[Livre]
Blocos: 20 até 39
```

Solicitação:

```
10 blocos
```

Depois:

```
[Ocupado]
Blocos: 20 até 29

[Livre]
Blocos: 30 até 39
```

---

## Concatenação

Sempre que dois nós ocupados ficarem adjacentes:

Antes:

```
[Ocupado] 0-9
[Ocupado] 10-19
```

Depois:

```
[Ocupado] 0-19
```

---

# LETRA C – Liberação de Memória

## Objetivo

Transformar regiões ocupadas em regiões livres.

O usuário pode informar:

* Blocos
* Endereços

---

## Caso 1 – Liberação Total

Antes:

```
[Ocupado]
0 até 19
```

Depois:

```
[Livre]
0 até 19
```

---

## Caso 2 – Liberação no Início

Antes:

```
[Ocupado]
0 até 19
```

Liberar:

```
0 até 9
```

Resultado:

```
[Livre]
0 até 9

[Ocupado]
10 até 19
```

---

## Caso 3 – Liberação no Final

Antes:

```
[Ocupado]
0 até 19
```

Liberar:

```
10 até 19
```

Resultado:

```
[Ocupado]
0 até 9

[Livre]
10 até 19
```

---

## Caso 4 – Liberação no Meio

Antes:

```
[Ocupado]
0 até 29
```

Liberar:

```
10 até 19
```

Resultado:

```
[Ocupado]
0 até 9

[Livre]
10 até 19

[Ocupado]
20 até 29
```

---

## Concatenação de Regiões Livres

Sempre que dois nós livres ficarem adjacentes:

Antes:

```
[Livre] 0-9
[Livre] 10-19
```

Depois:

```
[Livre] 0-19
```

---

# Menu do Sistema

Ao executar o programa, será exibido:

```
1 - Letra A: cadastrar arvore
2 - Letra A: imprimir arvore
3 - Letra B: alocar memoria
4 - Letra C: liberar por blocos
5 - Letra C: liberar por enderecos
0 - sair
```

---

# Compilação

### Linux

```bash
gcc main.c memoria45.c -o memoria45
```

### Windows (MinGW)

```bash
gcc main.c memoria45.c -o memoria45.exe
```

---

# Execução

Linux:

```bash
./memoria45
```

Windows:

```bash
memoria45.exe
```

---

# Conceitos de Sistemas Operacionais Aplicados

Este projeto aborda conceitos clássicos de gerenciamento de memória presentes em Sistemas Operacionais:

* Particionamento de memória.
* Alocação dinâmica.
* Liberação dinâmica.
* Fragmentação interna.
* Fragmentação externa.
* Fusão de partições adjacentes.
* Divisão de partições.
* Controle de regiões livres e ocupadas.

Esses conceitos são utilizados por diversos sistemas operacionais para gerenciamento eficiente dos recursos de memória.
