/******************************************************************************
 * IFMT - Instituto Federal de Educacao, Ciencia e Tecnologia de Mato Grosso
 * Disciplina: Estrutura de Dados
 * Descricao: Definicao das estruturas e funcoes de interface e variaveis.
 * Aluno: Abdiel A. Gouveia Silva
 * Data de Entrega: 07/06/2026
 ******************************************************************************/

#ifndef MENU_H
#define MENU_H

#include <stdbool.h>

typedef struct {
    float valores[26];
    bool definido[26];
} GerenciadorVariaveis;

void inicializar_gerenciador(GerenciadorVariaveis *gv);
void definir_variavel(GerenciadorVariaveis *gv, char var, float valor);
void definir_todas_as_variaveis(GerenciadorVariaveis *gv, const char *expressao_posfixa);
bool verificar_e_pedir_variaveis(GerenciadorVariaveis *gv, const char *expressao_posfixa);
void exibir_menu_principal(const char *infixa, const char *posfixa);
void iniciar_programa();
void limpar_tela();
bool confirmar_saida();

#endif
