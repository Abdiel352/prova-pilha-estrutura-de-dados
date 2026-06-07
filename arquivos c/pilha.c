/******************************************************************************
 * IFMT - Instituto Federal de Educacao, Ciencia e Tecnologia de Mato Grosso
 * Disciplina: Estrutura de Dados
 * Descricao: Implementacao das operacoes da pilha baseada em vetor dinamico.
 * Aluno: Abdiel A. Gouveia Silva
 * Data de Entrega: 07/06/2026
 ******************************************************************************/

#include "../arquivos h/pilha.h"
#include <stdlib.h>
#include <stdio.h>

Pilha criar(int m) {
    Pilha p = malloc(sizeof(struct {
        itemp *item;
        int topo_idx;
        int max;
    }));
    p->max = m;
    p->topo_idx = -1;
    p->item = malloc(m * sizeof(itemp));
    return p;
}

void destruir(Pilha *p) {
    if (p && *p) {
        free((*p)->item);
        free(*p);
        *p = NULL;
    }
}

bool vazia(Pilha p) {
    return p->topo_idx == -1;
}

bool cheia(Pilha p) {
    return p->topo_idx == p->max - 1;
}

itemp topo(Pilha p) {
    if (vazia(p)) {
        itemp erro = {TIPO_CHAR, {.c = '\0'}};
        return erro;
    }
    return p->item[p->topo_idx];
}

void empilhar(Pilha p, itemp x) {
    if (!cheia(p)) {
        p->topo_idx++;
        p->item[p->topo_idx] = x;
    } else {
        printf("Pilha cheia!\n");
    }
}

itemp desempilhar(Pilha p) {
    if (!vazia(p)) {
        itemp x = p->item[p->topo_idx];
        p->topo_idx--;
        return x;
    } else {
        printf("Pilha vazia!\n");
        itemp erro = {TIPO_CHAR, {.c = '\0'}};
        return erro;
    }
}

itemp item_char(char c) {
    itemp i;
    i.tipo = TIPO_CHAR;
    i.valor.c = c;
    return i;
}

itemp item_float(float f) {
    itemp i;
    i.tipo = TIPO_FLOAT;
    i.valor.f = f;
    return i;
}
