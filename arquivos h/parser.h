#ifndef PARSER_H
#define PARSER_H

#include "menu.h"

int prio(char o);
char* posfixa(char *e);
float avaliar_posfixa(char *e, GerenciadorVariaveis *gv);

#endif
