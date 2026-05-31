Segue um **README bem explicado** para seu projeto:

````markdown
# Sistema Acadêmico com Árvore 2-3 em C

Este projeto implementa um sistema acadêmico em linguagem C utilizando uma **Árvore 2-3** para armazenar e gerenciar dados de **cursos**, **disciplinas** e **alunos**.

A estrutura permite cadastrar, buscar, imprimir e remover informações mantendo os dados organizados por chaves numéricas, como código do curso, código da disciplina e matrícula do aluno.

## Estrutura do Projeto

O projeto está dividido nos seguintes arquivos:

```text
.
├── arv23.h
├── arv23.c
├── remover.c
└── main.c
````

## Descrição dos Arquivos

### `arv23.h`

Arquivo de cabeçalho do projeto.

Nele estão definidas as principais estruturas utilizadas pelo sistema:

* `InfAluno`: armazena matrícula, nome, código do curso, ano e semestre de ingresso.
* `InfCurso`: armazena código do curso, nome, quantidade de blocos, número de semanas e a árvore de disciplinas vinculada ao curso.
* `InfDisciplina`: armazena código da disciplina, nome, bloco e carga horária.
* `Dado`: união usada para armazenar curso, aluno ou disciplina.
* `Nobase`: nó da Árvore 2-3, contendo até duas informações e três filhos.

Também contém os protótipos das funções de inserção, busca, impressão e remoção. 

---

### `arv23.c`

Arquivo responsável pela implementação principal da Árvore 2-3.

Ele contém as funções de:

* busca de chave;
* criação de nós;
* verificação se um nó é folha;
* inserção de elementos;
* divisão de nós cheios;
* impressão de cursos, alunos e disciplinas;
* consultas específicas do sistema acadêmico.

A função `inserir_no` é a principal função de inserção. Ela trata a inclusão de novos dados na árvore e realiza a quebra de nós quando necessário, mantendo o balanceamento da Árvore 2-3. 

---

### `remover.c`

Arquivo dedicado à remoção de elementos da Árvore 2-3.

Ele implementa a função pública:

```c
int remover_no(Nobase **raiz, int chave);
```

Essa função remove uma chave da árvore e trata os casos de:

* remoção em nó folha;
* remoção em nó interno;
* substituição por sucessor;
* redistribuição com irmão esquerdo;
* redistribuição com irmão direito;
* fusão de nós;
* ajuste da raiz após underflow.

A remoção é mais complexa porque a Árvore 2-3 precisa continuar balanceada após a exclusão. 

---

### `main.c`

Arquivo principal do sistema.

Ele contém o menu interativo que permite ao usuário executar as operações do sistema, como:

* cadastrar curso;
* cadastrar disciplina;
* cadastrar aluno;
* listar alunos de um curso;
* listar cursos em ordem crescente;
* buscar curso por código;
* listar disciplinas de um curso;
* excluir disciplina;
* excluir curso sem disciplinas cadastradas.

Também há uma função `inserir_dados_teste`, que já carrega alguns cursos, disciplinas e alunos automaticamente para facilitar os testes iniciais. 

---

## Funcionalidades do Sistema

O sistema possui as seguintes funcionalidades:

### 1. Cadastrar Curso

Permite cadastrar um novo curso informando:

* código do curso;
* nome do curso;
* quantidade de blocos.

Cada curso é armazenado na árvore de cursos, organizada pelo código do curso.

---

### 2. Cadastrar Disciplina em um Curso

Permite cadastrar uma disciplina dentro de um curso já existente.

Cada disciplina possui:

* código da disciplina;
* nome da disciplina;
* bloco;
* carga horária.

As disciplinas ficam armazenadas em uma árvore própria dentro do curso.

---

### 3. Cadastrar Aluno

Permite cadastrar um aluno informando:

* matrícula;
* nome;
* código do curso;
* ano de ingresso;
* semestre de ingresso.

A árvore de alunos é organizada pela matrícula.

---

### 4. Listar Alunos de um Curso

Mostra a matrícula e o nome dos alunos pertencentes a um determinado curso.

---

### 5. Listar Alunos por Curso e Ano

Mostra os alunos de um curso que ingressaram em determinado ano.

---

### 6. Mostrar Quantidade de Alunos de um Curso

Conta e exibe quantos alunos estão vinculados a um curso específico.

---

### 7. Imprimir Cursos em Ordem Crescente

Percorre a árvore de cursos em ordem crescente pelo código do curso.

---

### 8. Buscar Curso por Código

Exibe os dados de um curso específico a partir do seu código.

---

### 9. Listar Cursos com Mesma Quantidade de Blocos

Mostra todos os cursos que possuem a mesma quantidade de blocos informada pelo usuário.

---

### 10. Listar Disciplinas de um Curso

Imprime as disciplinas de um curso em ordem crescente pelo código da disciplina.

---

### 11. Buscar Disciplina de um Curso

Exibe os dados de uma disciplina específica de um determinado curso.

---

### 12. Listar Disciplinas por Bloco

Mostra todas as disciplinas de um curso que pertencem a um determinado bloco.

---

### 13. Listar Disciplinas por Carga Horária

Mostra todas as disciplinas de um curso com uma carga horária específica.

---

### 14. Excluir Disciplina

Remove uma disciplina de um curso, utilizando a função de remoção da Árvore 2-3.

---

### 15. Excluir Curso

Remove um curso apenas se ele não possuir disciplinas cadastradas.

Essa verificação evita que um curso seja excluído enquanto ainda possui disciplinas vinculadas.

---

## Como Compilar

No terminal, dentro da pasta do projeto, execute:

```bash
gcc main.c arv23.c remover.c -o sistema
```

## Como Executar

Após compilar, execute:

```bash
./sistema
```

No Windows, use:

```bash
sistema.exe
```

---

## Exemplo de Uso

Ao iniciar o programa, será exibido o menu:

```text
==================== MENU PRINCIPAL ====================
 1. Cadastrar Curso
 2. Cadastrar Disciplina em um Curso
 3. Cadastrar Aluno
 4. Alunos de um curso (Matricula e Nome)
 5. Alunos por curso e ano de ingresso
 6. Quantidade de alunos de um curso
 7. Imprimir arvore de cursos (Ordem Crescente)
 8. Imprimir dados de um curso especifico
 9. Cursos com uma mesma quantidade de blocos
10. Disciplinas de um curso (Ordem Crescente)
11. Dados de uma disciplina de um curso
12. Disciplinas de um determinado bloco de um curso
13. Disciplinas de um curso com a mesma carga horaria
14. Excluir uma disciplina
15. Excluir um curso (sem disciplinas vinculadas)
 0. Sair
========================================================
```

Basta digitar o número da opção desejada e preencher os dados solicitados.

---

## Estrutura da Árvore 2-3

A Árvore 2-3 é uma árvore balanceada em que cada nó pode conter:

* 1 informação e 2 filhos;
* 2 informações e 3 filhos.

No projeto, cada nó possui:

```c
struct nobase {
    Tipo_dado tipo;
    Dado info1;
    Dado info2;
    int num_infos;
    Nobase *esq;
    Nobase *cen;
    Nobase *dir;
};
```

A árvore mantém os dados ordenados, permitindo buscas, inserções e remoções de forma eficiente.

---

## Observações Importantes

Este projeto utiliza a mesma estrutura de nó para armazenar cursos, alunos e disciplinas. Para isso, é usada uma `union`, chamada `Dado`.

Cada tipo de dado possui uma chave diferente:

* Curso: `cod_curso`;
* Aluno: `matricula`;
* Disciplina: `cod_disciplinas`.

A função `buscar_chave_tipo` identifica qual chave deve ser usada de acordo com o tipo de dado armazenado. 

---

## Possíveis Melhorias

Algumas melhorias que podem ser feitas futuramente:

* impedir cadastro de cursos repetidos;
* impedir cadastro de alunos com matrícula repetida;
* inicializar corretamente todas as variáveis auxiliares antes do uso;
* melhorar mensagens quando uma busca não encontra resultados;
* liberar toda a memória alocada antes de encerrar o programa;
* separar melhor as funções de curso, aluno e disciplina em arquivos próprios;
* corrigir acentuação em nomes de campos, evitando identificadores como `endereço_disciplina`.

---

## Autores

Projeto desenvolvido para fins acadêmicos, com foco no estudo de Árvores 2-3 em linguagem C.

```
```
