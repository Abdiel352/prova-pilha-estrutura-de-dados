#ifndef MENU_H
#define MENU_H

#include <stdbool.h>

typedef struct {
    float valores[26];    // Armazena valores para A-Z
    bool definido[26];    // Marca se a variável foi definida
} GerenciadorVariaveis;

void inicializar_gerenciador(GerenciadorVariaveis *gv);
void definir_variavel(GerenciadorVariaveis *gv, char var, float valor);
void definir_todas_as_variaveis(GerenciadorVariaveis *gv, const char *expressao_posfixa);
bool verificar_e_pedir_variaveis(GerenciadorVariaveis *gv, const char *expressao_posfixa);
void exibir_menu_principal();
void limpar_tela();
bool confirmar_saida();

#endif
