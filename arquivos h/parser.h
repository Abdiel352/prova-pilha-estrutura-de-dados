/******************************************************************************
 * IFMT - Instituto Federal de Educacao, Ciencia e Tecnologia de Mato Grosso
 * Disciplina: Estrutura de Dados
 * Descricao: Definicao das funcoes de conversao e avaliacao de expressoes.
 * Aluno: Abdiel A. Gouveia Silva
 * Data de Entrega: 07/06/2026
 ******************************************************************************/

#ifndef PARSER_H
#define PARSER_H

#include "menu.h"
#include <stdbool.h>

int prio(char o);
char* posfixa(char *e);
float avaliar_posfixa(char *e, GerenciadorVariaveis *gv);
bool gerar_sugestao(const char *original, char *sugestao);

#endif
