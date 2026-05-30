Abaixo está um README bem explicado com base nos 3 arquivos enviados: `arvore(2).c`, `arvore(2).h` e `main(2).c`.   

````md
# Sistema Acadêmico com Árvore Rubro-Negra em C

## Descrição

Este projeto implementa um sistema acadêmico em linguagem C utilizando Árvores Rubro-Negras para armazenar e organizar dados de cursos, alunos e disciplinas.

O sistema permite cadastrar, consultar e remover informações acadêmicas, mantendo os dados organizados em árvores balanceadas. A estrutura principal utilizada é uma árvore binária de busca balanceada por cores, onde cada nó pode ser vermelho ou preto.

O programa trabalha com três tipos principais de dados:

- Cursos
- Alunos
- Disciplinas

Cada tipo de dado é armazenado em uma árvore própria ou em uma árvore associada.

---

## Estrutura dos Arquivos

O projeto é dividido em três arquivos principais:

```text
arvore.h
arvore.c
main.c
````

---

## Arquivo `arvore.h`

O arquivo `arvore.h` contém as declarações das estruturas e das funções utilizadas no sistema.

Nele são definidos os tipos opacos:

```c
typedef struct infaluno InfAluno;
typedef struct infcurso InfCurso;
typedef struct infdicipina InfDisciplina;
typedef union dado Dado;
typedef struct nobase Nobase;
```

Também são declaradas funções para:

* Inserção na árvore
* Remoção na árvore
* Busca
* Rotações
* Balanceamento
* Cadastro de alunos
* Cadastro de cursos
* Cadastro de disciplinas
* Impressões e consultas
* Remoção de disciplinas e cursos

---

## Arquivo `arvore.c`

O arquivo `arvore.c` contém a implementação das estruturas e das funções.

### Estruturas principais

#### Aluno

```c
struct infaluno {
  int matricula;
  char nome[MAX_NOME];
  int cod_curso;
  int ano_ingresso;
  int semestre_ingresso;
};
```

Armazena os dados de um aluno.

---

#### Curso

```c
struct infcurso {
  int cod_curso;
  char nome_curso[MAX_NOME];
  int quant_blocos;
  int num_semanas;
  Nobase *endereço_disciplina;
};
```

Armazena os dados de um curso.

Cada curso possui também uma árvore própria de disciplinas, apontada por:

```c
Nobase *endereço_disciplina;
```

---

#### Disciplina

```c
struct infdicipina {
  int cod_disciplinas;
  char nome_disciplina[MAX_NOME];
  int bloco;
  int carga_horaria;
};
```

Armazena os dados de uma disciplina.

---

#### Nó base da árvore

```c
struct nobase {
  Tipo_dado tipo;
  Dado dado;
  Cor cor;
  Nobase *esq;
  Nobase *dir;
};
```

Cada nó da árvore pode armazenar um curso, um aluno ou uma disciplina.

A identificação do tipo é feita pelo campo:

```c
Tipo_dado tipo;
```

---

## Árvore Rubro-Negra

O projeto utiliza uma estrutura de árvore rubro-negra para manter os dados balanceados.

As cores possíveis são:

```c
typedef enum {
  Vermelho,
  Preto
} Cor;
```

As principais funções de balanceamento são:

```c
rotacionar_esq()
rotacionar_dir()
troca_cor()
balancear()
mover_vermelho_esquerda()
mover_vermelho_direita()
```

Essas funções mantêm a árvore organizada após inserções e remoções.

---

## Tipos de Dados Armazenados

O sistema usa um `enum` para diferenciar o tipo de informação armazenada em cada nó:

```c
typedef enum {
  CURSO,
  ALUNO,
  DISCIPLINA
} Tipo_dado;
```

E usa uma `union` para armazenar somente um tipo de dado por vez:

```c
union dado {
  InfCurso info_curso;
  InfAluno info_aluno;
  InfDisciplina info_disciplina;
};
```

---

## Funcionalidades do Sistema

O menu principal oferece as seguintes opções:

```text
1  - Cadastrar Curso
2  - Cadastrar Aluno
3  - Cadastrar Disciplina
4  - Mostrar alunos de um curso
5  - Mostrar alunos de um curso por ano
6  - Mostrar quantidade de alunos de um curso
7  - Mostrar cursos em ordem crescente
8  - Mostrar dados de um curso
9  - Mostrar cursos por quantidade de blocos
10 - Mostrar disciplinas de um curso
11 - Mostrar dados de uma disciplina
12 - Mostrar disciplinas de um bloco
13 - Mostrar disciplinas por carga horaria
14 - Remover disciplina de um curso
15 - Remover curso sem disciplinas
16 - Remover aluno
0  - Sair
```

---

## Cadastro de Curso

A opção 1 permite cadastrar um curso.

Dados solicitados:

* Código do curso
* Nome do curso
* Quantidade de blocos
* Número de semanas

O código do curso não pode ser repetido.

O número de semanas aceito deve ser:

```text
15, 18 ou 20
```

Após o cadastro, o curso é inserido na árvore de cursos.

---

## Cadastro de Aluno

A opção 2 permite cadastrar um aluno.

Dados solicitados:

* Matrícula
* Nome
* Código do curso
* Ano de ingresso
* Semestre de ingresso

Antes de cadastrar um aluno, é necessário existir pelo menos um curso cadastrado.

O sistema verifica se:

* A matrícula ainda não existe
* O código do curso informado existe
* O ano de ingresso é válido

Após o cadastro, o aluno é inserido na árvore de alunos.

---

## Cadastro de Disciplina

A opção 3 permite cadastrar disciplinas em um curso.

Dados solicitados:

* Código do curso
* Código da disciplina
* Nome da disciplina
* Bloco
* Carga horária

A disciplina é cadastrada dentro da árvore de disciplinas do curso escolhido.

O sistema verifica se:

* O curso existe
* O código da disciplina não está repetido naquele curso
* O bloco informado é válido
* A carga horária é múltipla do número de semanas do curso

---

## Consultas Disponíveis

### Mostrar alunos de um curso

Mostra matrícula e nome dos alunos pertencentes a determinado curso.

---

### Mostrar alunos de um curso por ano

Mostra matrícula e nome dos alunos de um curso específico que ingressaram em determinado ano.

---

### Mostrar quantidade de alunos de um curso

Percorre a árvore de alunos e conta quantos pertencem ao curso informado.

---

### Mostrar cursos em ordem crescente

Percorre a árvore de cursos em ordem crescente pelo código do curso.

---

### Mostrar dados de um curso

Busca o curso pelo código e imprime seus dados.

---

### Mostrar cursos por quantidade de blocos

Lista todos os cursos que possuem a quantidade de blocos informada pelo usuário.

---

### Mostrar disciplinas de um curso

Busca o curso pelo código e imprime sua árvore de disciplinas em ordem crescente.

---

### Mostrar dados de uma disciplina

Busca uma disciplina específica dentro de um curso informado.

---

### Mostrar disciplinas de um bloco

Lista as disciplinas de determinado bloco dentro de um curso.

---

### Mostrar disciplinas por carga horária

Lista as disciplinas de um curso que possuem determinada carga horária.

---

## Remoções Disponíveis

### Remover disciplina de um curso

A opção 14 remove uma disciplina de dentro da árvore de disciplinas de um curso.

O usuário informa:

* Código do curso
* Código da disciplina

Se a disciplina existir, ela é removida.

---

### Remover curso sem disciplinas

A opção 15 remove um curso somente se ele não possuir disciplinas cadastradas.

Isso evita remover um curso que ainda possui dados relacionados.

---

### Remover aluno

A opção 16 remove um aluno da árvore de alunos a partir da matrícula.

---

## Compilação

Para compilar o projeto, use:

```bash
gcc main.c arvore.c -o sistema
```

Caso seus arquivos estejam com os nomes enviados:

```bash
gcc "main(2).c" "arvore(2).c" -o sistema
```

---

## Execução

No Linux ou terminal Git Bash:

```bash
./sistema
```

No Windows PowerShell ou CMD:

```bash
sistema.exe
```

---

## Exemplo de Uso

### 1. Cadastrar curso

```text
Codigo do curso: 10
Nome do curso: Sistemas de Informação
Quantidade de blocos: 8
Quantidade de semanas: 15
```

---

### 2. Cadastrar aluno

```text
Matricula: 2024001
Nome: João Silva
Codigo do curso: 10
Ano de ingresso: 2024
Semestre de ingresso: 1
```

---

### 3. Cadastrar disciplina

```text
Codigo do curso: 10
Codigo da disciplina: 101
Nome da disciplina: Algoritmos
Bloco: 1
Carga horaria: 60
```

---

## Observações Importantes

O código usa Árvores Rubro-Negras para manter as informações balanceadas.

Cada árvore é organizada por uma chave principal:

```text
Cursos      -> código do curso
Alunos      -> matrícula
Disciplinas -> código da disciplina
```

As disciplinas não ficam em uma árvore global. Cada curso possui sua própria árvore de disciplinas.

---


## Objetivo Acadêmico

O objetivo do projeto é praticar:

* Estruturas de dados avançadas
* Árvores balanceadas
* Árvores Rubro-Negras
* Ponteiros em C
* Alocação dinâmica de memória
* Modularização em arquivos `.h` e `.c`
* Cadastro, busca, consulta e remoção de dados
* Organização de informações acadêmicas em estruturas hierárquicas

---

## Autoria

Projeto desenvolvido em linguagem C para fins acadêmicos.

```
```
