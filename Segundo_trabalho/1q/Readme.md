# Sistema Acadêmico com Árvore Rubro-Negra em C

Este projeto implementa um sistema acadêmico em linguagem C utilizando uma estrutura de Árvore Rubro-Negra para armazenar e manipular dados de cursos, alunos e disciplinas.

## Estrutura do Projeto

O projeto está dividido em três arquivos principais:

- `main.c`: contém o menu principal e o fluxo de interação com o usuário.
- `arvore.h`: contém as declarações das estruturas e funções.
- `arvore.c`: contém a implementação das funções da árvore, cadastros, consultas e remoções.

## Funcionalidades

O sistema permite:

### Cadastros

- Cadastrar cursos.
- Cadastrar alunos.
- Cadastrar disciplinas vinculadas a cursos.

### Consultas

- Listar alunos de um curso.
- Listar alunos de um curso por ano de ingresso.
- Mostrar a quantidade de alunos de um curso.
- Listar cursos em ordem crescente.
- Buscar dados de um curso pelo código.
- Listar cursos pela quantidade de blocos.
- Listar disciplinas de um curso.
- Buscar dados de uma disciplina.
- Listar disciplinas por bloco.
- Listar disciplinas por carga horária.

### Remoções

- Remover disciplina de um curso.
- Remover curso somente se ele não possuir disciplinas cadastradas.
- Remover aluno pela matrícula.

## Estruturas Utilizadas

O sistema trabalha com uma estrutura genérica chamada `Nobase`, que pode armazenar três tipos de dados:

- Curso
- Aluno
- Disciplina

Cada nó possui:

- Tipo do dado armazenado.
- União com as informações específicas.
- Cor do nó.
- Ponteiro para o filho esquerdo.
- Ponteiro para o filho direito.

A árvore utiliza os conceitos de Árvore Rubro-Negra, incluindo:

- Rotações à esquerda.
- Rotações à direita.
- Troca de cores.
- Balanceamento após inserções e remoções.

## Como Compilar

No terminal, dentro da pasta do projeto, execute:

```bash
gcc main.c arvore.c -o sistema