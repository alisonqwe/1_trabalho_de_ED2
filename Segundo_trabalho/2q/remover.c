#include "arv23.h"
#include <string.h>
#include <stdlib.h>

/* Declaração da função auxiliar definida em arv23.c */
int buscar_chave_tipo(Dado info, Tipo_dado tipo);

typedef enum {
    OK,
    UNDERFLOW,
    NAO_ENCONTRADO
} StatusRemocao;

static StatusRemocao redistribuir_com_irmao_esquerdo(
    Nobase **ponteiro_filho_no_pai, Nobase *pai, Nobase *irmao_esq, short pos_filho);

static StatusRemocao redistribuir_com_irmao_direito(
    Nobase **ponteiro_filho_no_pai, Nobase *pai, Nobase *irmao_dir, short pos_filho);

static StatusRemocao fundir_com_irmao_esquerdo(
    Nobase **ponteiro_filho_no_pai, Nobase *pai, Nobase *irmao_esq, short pos_filho);

static StatusRemocao fundir_com_irmao_direito(
    Nobase **ponteiro_filho_no_pai, Nobase *pai, Nobase *irmao_dir, short pos_filho);

static StatusRemocao tratar_underflow(
    Nobase **ponteiro_filho_no_pai, Nobase *pai);

static Dado remover_recursivo(
    Nobase **ponteiro_no_atual, int chave, StatusRemocao *status_final);

/* ── Macros para ler a chave de info1/info2 de um nó ── */
#define CHAVE1(no)  buscar_chave_tipo((no)->info1, (no)->tipo)
#define CHAVE2(no)  buscar_chave_tipo((no)->info2, (no)->tipo)

/* ═══════════════════════════════════════════════════════════════ */

static StatusRemocao redistribuir_com_irmao_esquerdo(
    Nobase **ponteiro_filho_no_pai, Nobase *pai, Nobase *irmao_esq, short pos_filho)
{
    Nobase *filho = *ponteiro_filho_no_pai;
    Dado    chave_pai_desce;
    Nobase *filho_transferido    = irmao_esq->dir;
    Nobase *filho_original_unico = (filho->esq != NULL) ? filho->esq : filho->cen;

    if (pos_filho == 1) {
        chave_pai_desce = pai->info1;
        pai->info1      = irmao_esq->info2;
    } else {
        chave_pai_desce = pai->info2;
        pai->info2      = irmao_esq->info2;
    }

    filho->info1     = chave_pai_desce;
    filho->num_infos = 1;
    filho->esq       = filho_transferido;
    filho->cen       = filho_original_unico;
    filho->dir       = NULL;

    irmao_esq->num_infos = 1;
    irmao_esq->dir       = NULL;

    return OK;
}

static StatusRemocao redistribuir_com_irmao_direito(
    Nobase **ponteiro_filho_no_pai, Nobase *pai, Nobase *irmao_dir, short pos_filho)
{
    Nobase *filho = *ponteiro_filho_no_pai;
    Dado    chave_pai_desce;
    Nobase *filho_transferido    = irmao_dir->esq;
    Nobase *filho_original_unico = (filho->esq != NULL) ? filho->esq : filho->cen;

    if (pos_filho == 0) {
        chave_pai_desce = pai->info1;
        pai->info1      = irmao_dir->info1;
    } else {
        chave_pai_desce = pai->info2;
        pai->info2      = irmao_dir->info1;
    }

    filho->info1     = chave_pai_desce;
    filho->num_infos = 1;
    filho->esq       = filho_original_unico;
    filho->cen       = filho_transferido;
    filho->dir       = NULL;

    irmao_dir->info1     = irmao_dir->info2;
    irmao_dir->num_infos = 1;
    irmao_dir->esq       = irmao_dir->cen;
    irmao_dir->cen       = irmao_dir->dir;
    irmao_dir->dir       = NULL;

    return OK;
}

static StatusRemocao fundir_com_irmao_esquerdo(
    Nobase **ponteiro_filho_no_pai, Nobase *pai, Nobase *irmao_esq, short pos_filho)
{
    Nobase       *filho_underflow      = *ponteiro_filho_no_pai;
    Dado          chave_pai_desce;
    StatusRemocao status_pai           = OK;
    Nobase       *filho_u_remanescente =
        (filho_underflow->esq != NULL) ? filho_underflow->esq : filho_underflow->cen;

    if (pai->num_infos == 1) {
        chave_pai_desce = pai->info1;
        pai->num_infos  = 0;
        status_pai      = UNDERFLOW;
    } else {
        if (pos_filho == 1) {
            chave_pai_desce = pai->info1;
            pai->info1      = pai->info2;
        } else {
            chave_pai_desce = pai->info2;
        }
        pai->num_infos = 1;
    }

    irmao_esq->info2     = chave_pai_desce;
    irmao_esq->num_infos = 2;
    irmao_esq->dir       = filho_u_remanescente;

    if (pos_filho == 1) { pai->cen = pai->dir; pai->dir = NULL; }
    else                 { pai->dir = NULL; }

    if (status_pai == UNDERFLOW) { pai->cen = NULL; pai->dir = NULL; }

    free(filho_underflow);
    return status_pai;
}

static StatusRemocao fundir_com_irmao_direito(
    Nobase **ponteiro_filho_no_pai, Nobase *pai, Nobase *irmao_dir, short pos_filho)
{
    Nobase       *filho_underflow      = *ponteiro_filho_no_pai;
    Dado          chave_pai_desce;
    StatusRemocao status_pai           = OK;
    Nobase       *filho_u_remanescente =
        (filho_underflow->esq != NULL) ? filho_underflow->esq : filho_underflow->cen;
    Nobase *irmao_d_esq = irmao_dir->esq;
    Nobase *irmao_d_cen = irmao_dir->cen;

    if (pai->num_infos == 1) {
        chave_pai_desce = pai->info1;
        pai->num_infos  = 0;
        status_pai      = UNDERFLOW;
    } else {
        if (pos_filho == 0) {
            chave_pai_desce = pai->info1;
            pai->info1      = pai->info2;
        } else {
            chave_pai_desce = pai->info2;
        }
        pai->num_infos = 1;
    }

    irmao_dir->info2     = irmao_dir->info1;
    irmao_dir->info1     = chave_pai_desce;
    irmao_dir->num_infos = 2;
    irmao_dir->esq       = filho_u_remanescente;
    irmao_dir->cen       = irmao_d_esq;
    irmao_dir->dir       = irmao_d_cen;

    if (pos_filho == 0) { pai->esq = pai->cen; pai->cen = pai->dir; pai->dir = NULL; }
    else                { pai->cen = pai->dir; pai->dir = NULL; }

    if (status_pai == UNDERFLOW) { pai->cen = NULL; pai->dir = NULL; }

    free(filho_underflow);
    return status_pai;
}

static StatusRemocao tratar_underflow(
    Nobase **ponteiro_filho_no_pai, Nobase *pai)
{
    StatusRemocao status_final      = OK;
    Nobase       *filho_com_underflow = *ponteiro_filho_no_pai;

    if (filho_com_underflow != NULL && filho_com_underflow->num_infos <= 0) {
        if (pai == NULL) {
            status_final = UNDERFLOW;
        } else {
            Nobase *irmao_esq = NULL;
            Nobase *irmao_dir = NULL;
            short   pos_filho = -1;

            if (pai->esq == filho_com_underflow) {
                pos_filho = 0;
                irmao_dir = pai->cen;
            } else if (pai->cen == filho_com_underflow) {
                pos_filho = 1;
                irmao_esq = pai->esq;
                if (pai->num_infos == 2) irmao_dir = pai->dir;
            } else if (pai->num_infos == 2 && pai->dir == filho_com_underflow) {
                pos_filho = 2;
                irmao_esq = pai->cen;
            }

            if      (irmao_dir != NULL && irmao_dir->num_infos == 2)
                status_final = redistribuir_com_irmao_direito(ponteiro_filho_no_pai, pai, irmao_dir, pos_filho);
            else if (irmao_esq != NULL && irmao_esq->num_infos == 2)
                status_final = redistribuir_com_irmao_esquerdo(ponteiro_filho_no_pai, pai, irmao_esq, pos_filho);
            else if (irmao_dir != NULL && irmao_dir->num_infos == 1)
                status_final = fundir_com_irmao_direito(ponteiro_filho_no_pai, pai, irmao_dir, pos_filho);
            else if (irmao_esq != NULL && irmao_esq->num_infos == 1)
                status_final = fundir_com_irmao_esquerdo(ponteiro_filho_no_pai, pai, irmao_esq, pos_filho);
        }
    }
    return status_final;
}

static Dado remover_recursivo(
    Nobase **ponteiro_no_atual, int chave, StatusRemocao *status_final)
{
    Dado    dado_removido;
    memset(&dado_removido, 0, sizeof(Dado));
    *status_final = NAO_ENCONTRADO;

    Nobase *no_atual = *ponteiro_no_atual;
    if (no_atual == NULL) return dado_removido;

    *status_final = UNDERFLOW;

    Nobase **proximo        = NULL;
    short   encontrado_aqui = 0;
    short   indice_removido = -1;

    int chave1 = CHAVE1(no_atual);
    int chave2 = (no_atual->num_infos == 2) ? CHAVE2(no_atual) : -1;

    if (chave == chave1) {
        dado_removido   = no_atual->info1;
        encontrado_aqui = 1;
        indice_removido = 0;
    } else if (no_atual->num_infos == 2 && chave == chave2) {
        dado_removido   = no_atual->info2;
        encontrado_aqui = 1;
        indice_removido = 1;
    } else if (chave < chave1) {
        proximo = &no_atual->esq;
    } else if (no_atual->num_infos == 1 || chave < chave2) {
        proximo = &no_atual->cen;
    } else {
        proximo = &no_atual->dir;
    }

    if (encontrado_aqui) {
        if (ehfolha(no_atual)) {
            if (no_atual->num_infos == 2) {
                if (indice_removido == 0) no_atual->info1 = no_atual->info2;
                memset(&no_atual->info2, 0, sizeof(Dado));
                no_atual->num_infos = 1;
                *status_final = OK;
            } else {
                memset(&no_atual->info1, 0, sizeof(Dado));
                no_atual->num_infos = 0;
                *status_final = UNDERFLOW;
            }
        } else {
            Nobase **sub_sucessor = (indice_removido == 0)
                                    ? &no_atual->cen
                                    : &no_atual->dir;
            Nobase *no_sucessor = buscar_menor_elemento(*sub_sucessor);

            if (no_sucessor != NULL) {
                Dado valor_sucessor = no_sucessor->info1;
                int  chave_suc      = CHAVE1(no_sucessor);

                if (indice_removido == 0) no_atual->info1 = valor_sucessor;
                else                      no_atual->info2 = valor_sucessor;

                dado_removido = remover_recursivo(sub_sucessor, chave_suc, status_final);

                if (*status_final == UNDERFLOW)
                    *status_final = tratar_underflow(sub_sucessor, no_atual);
            } else {
                *status_final = OK;
            }
        }
    } else if (proximo != NULL) {
        dado_removido = remover_recursivo(proximo, chave, status_final);
        if (*status_final == UNDERFLOW)
            *status_final = tratar_underflow(proximo, no_atual);
    }

    return dado_removido;
}

/* ── Interface pública — assinatura idêntica ao .h original ── */
int remover_no(Nobase **raiz, int chave)
{
    int sucesso = 0;
    if (raiz == NULL || *raiz == NULL) return sucesso;

    StatusRemocao status;
    remover_recursivo(raiz, chave, &status);

    if (*raiz != NULL && (*raiz)->num_infos == 0) {
        Nobase *raiz_antiga = *raiz;
        Nobase *nova_raiz   = (raiz_antiga->esq != NULL)
                              ? raiz_antiga->esq
                              : raiz_antiga->cen;
        free(raiz_antiga);
        *raiz  = nova_raiz;
        status = OK;
    }

    if (status == OK) sucesso = 1;
    return sucesso;
}