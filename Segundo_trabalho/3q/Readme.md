# README — Gerenciador de Memória com Árvore 4-5 em C

## Descrição

Este projeto implementa um **gerenciador de memória** utilizando uma **Árvore 4-5**, também conhecida como uma **B-Tree de ordem 5**.

A memória é dividida em blocos lógicos de **1 MB**, e cada registro da árvore representa uma faixa contínua de blocos, podendo estar:

```text
L - Livre
O - Ocupado
```

Cada registro armazena:

```text
situação
bloco inicial
bloco final
endereço inicial
endereço final
```

---

## Funcionalidades

O programa resolve as três letras da questão:

### Letra A — Cadastro da memória

Permite cadastrar as faixas da memória.

O usuário informa:

```text
situação do primeiro nó
endereço inicial
endereço final
```

Depois disso, o sistema alterna automaticamente entre Livre e Ocupado.

---

### Letra B — Alocação de memória

Permite ao usuário informar uma quantidade de blocos para alocar.

O sistema:

```text
busca um trecho Livre suficiente
aloca os blocos solicitados
divide o trecho se sobrar espaço livre
concatena com vizinhos Ocupados quando necessário
mantém a estrutura da Árvore 4-5
```

---

### Letra C — Liberação de memória

Permite ao usuário informar um intervalo de blocos para liberar.

O sistema:

```text
localiza o trecho Ocupado correspondente
libera o intervalo informado
divide o trecho ocupado se necessário
concatena com vizinhos Livres quando necessário
mantém a estrutura da Árvore 4-5
```

---

## Estrutura dos arquivos

```text
projeto/
│
├── gerenciador.h
├── gerenciador.c
└── main.c
```

---

## Compilação

No terminal, use:

```bash
gcc main.c gerenciador.c -o programa
```

---

## Execução

Depois de compilar:

```bash
./programa
```

No Windows:

```bash
programa.exe
```

---

## Menu do sistema

```text
===== GERENCIADOR DE MEMORIA - ARVORE 4-5 =====
1 - Cadastrar memoria
2 - Imprimir memoria
3 - Alocar memoria
4 - Liberar blocos
0 - Sair
```

---

## Exemplo de uso

### Cadastro

```text
Último endereço da memória: 10485759
Situação inicial: L
Endereço inicial: 0
Endereço final: 3145727
Próximo endereço final: 6291455
Próximo endereço final: 10485759
```

Resultado:

```text
[L] Blocos 0 até 2
[O] Blocos 3 até 5
[L] Blocos 6 até 9
```

---

### Alocação

Se o usuário pedir:

```text
2 blocos
```

O sistema pode transformar:

```text
[L] Blocos 0 até 2
```

em:

```text
[O] Blocos 0 até 1
[L] Blocos 2 até 2
```

---

### Liberação

Se o usuário liberar:

```text
Bloco inicial: 3
Bloco final: 5
```

O sistema transforma:

```text
[O] Blocos 3 até 5
```

em:

```text
[L] Blocos 3 até 5
```

Se houver livres vizinhos, eles são concatenados.

---

## Regras respeitadas

O programa mantém as regras principais da questão:

```text
A memória é dividida em blocos de 1 MB.
Cada nó guarda situação, blocos e endereços.
A Árvore 4-5 possui no máximo 4 chaves por nó.
Cada nó pode ter no máximo 5 filhos.
A árvore é mantida ordenada pelo bloco inicial.
Blocos adjacentes com a mesma situação são concatenados.
```

---

## Observação

A implementação da alocação e liberação trabalha diretamente na **Árvore 4-5**, usando inserção e remoção, sem reconstruir a árvore por vetor.
