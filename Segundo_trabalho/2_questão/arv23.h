#ifndef ARV23
#define ARV23
typedef struct infaluno InfAluno;
typedef struct infcurso InfCurso;
typedef struct infdicipina InfDisciplina;
typedef union dado Dado;
typedef struct nobase Nobase;
// oque falta :
// Refazer ou revisar com muito cuidado juntar_nos_internos_centro_direita.
// Refazer ou revisar juntar_nos_internos_esquerda_centro.
// Não deixar pai interno apenas com num_infos = 0 sem propagar correção.
// Na preparar_esquerda_centro_direita_info1, decidir o caso antes de mover infos.
// Não deixar sucesso = 0 quando cen é folha e dir tem mais de 3 infos; trate esse caso.
// Criar testes com impressão em ordem após cada remoção.
// Testar todos os casos de folha.
// Depois testar remoções internas.
// Depois testar raiz diminuindo altura.

void emprestar_folha_cen_para_esq(Nobase **) ;
void emprestar_folha_esq_para_cen(Nobase **) ;
void emprestar_folha_dir_para_cen(Nobase **) ;
void emprestar_folha_cen_para_dir(Nobase **) ;
int contar_infos(Nobase *);
int preparar_esquerda_centro_direita_info1(Nobase **, Nobase **);
int ehfolha(Nobase *);
int remover_no(Nobase ** , Nobase **, int );
int remover(Nobase **, int );
int remover_folha_info1(Nobase **, Nobase **);
int remover_no_info1(Nobase **, Nobase **);
int remover_no_info2(Nobase **);
int devolver_chave_info1(Nobase *);
int devolver_chave_info2(Nobase *) ;
Nobase *buscar_menor(Nobase *);
Nobase *buscar_maior(Nobase *);

int posicao_filho(Nobase *pai, Nobase *filho);

void juntar_nos(Nobase **no, Nobase **pai);
void juntar_nos_internos_centro_direita(Nobase **);
void juntar_nos_folhas_centro_direita(Nobase **) ;
void juntar_nos_internos_esquerda_centro(Nobase **o, Nobase **);


void imprimir_em_ordem(Nobase *) ;



#endif