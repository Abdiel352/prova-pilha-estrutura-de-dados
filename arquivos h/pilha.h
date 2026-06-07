/******************************************************************************
 * IFMT - Instituto Federal de Educacao, Ciencia e Tecnologia de Mato Grosso
 * Disciplina: Estrutura de Dados
 * Descricao: Definicao da estrutura da Pilha e prototipagem de suas funcoes.
 * Aluno: Abdiel A. Gouveia Silva
 * Data de Entrega: 07/06/2026
 ******************************************************************************/

#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>

typedef enum { TIPO_CHAR, TIPO_FLOAT } TipoItem;

typedef struct {
    TipoItem tipo;
    union {
        char c;
        float f;
    } valor;
} itemp;

typedef struct {
    itemp *item;
    int topo_idx;
    int max;
} *Pilha;
    
Pilha criar(int max);
void destruir(Pilha *p);
void empilhar(Pilha p, itemp x);
itemp desempilhar(Pilha p);
itemp topo(Pilha p);
bool vazia(Pilha p);
bool cheia(Pilha p);

itemp item_char(char c);
itemp item_float(float f);

#endif
