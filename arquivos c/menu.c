#include "../arquivos h/menu.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

void inicializar_gerenciador(GerenciadorVariaveis *gv) {
    for (int i = 0; i < 26; i++) {
        gv->definido[i] = false;
        gv->valores[i] = 0.0f;
    }
}

void definir_variavel(GerenciadorVariaveis *gv, char var, float valor) {
    int idx = toupper(var) - 'A';
    if (idx >= 0 && idx < 26) {
        gv->valores[idx] = valor;
        gv->definido[idx] = true;
    }
}

void definir_todas_as_variaveis(GerenciadorVariaveis *gv, const char *expressao_posfixa) {
    bool usada[26] = {false};
    bool tem_expressao = (expressao_posfixa != NULL && strlen(expressao_posfixa) > 0);

    if (tem_expressao) {
        // Marca quais variáveis existem na expressão
        for (int i = 0; expressao_posfixa[i]; i++) {
            if (isalpha(expressao_posfixa[i])) {
                usada[toupper(expressao_posfixa[i]) - 'A'] = true;
            }
        }
        printf("\n--- Definindo valores para as variaveis da expressao ---\n");
    } else {
        // Se não tem expressão, marca todas como "usadas" para permitir definir antecipadamente
        for (int i = 0; i < 26; i++) usada[i] = true;
        printf("\n--- Definindo valores para todas as variaveis (A-Z) ---\n");
    }

    printf("Pressione Enter para pular ou manter o valor atual.\n");
    for (int i = 0; i < 26; i++) {
        if (!usada[i]) continue;

        char var = 'A' + i;
        char buffer[32];
        printf("Valor para %c (atual: %.2f): ", var, gv->valores[i]);
        
        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (buffer[0] != '\n') {
                gv->valores[i] = atof(buffer);
                gv->definido[i] = true;
            }
        }
    }
    printf("Finalizado!\n");
}

bool verificar_e_pedir_variaveis(GerenciadorVariaveis *gv, const char *expressao_posfixa) {
    bool todas_definidas = true;
    
    // Primeiro check para ver se falta algo
    for (int i = 0; expressao_posfixa[i]; i++) {
        if (isalpha(expressao_posfixa[i])) {
            int idx = toupper(expressao_posfixa[i]) - 'A';
            if (!gv->definido[idx]) {
                todas_definidas = false;
                break;
            }
        }
    }

    if (!todas_definidas) {
        printf("\nAlgumas variaveis nao foram definidas. Deseja informar os valores agora? (S/N): ");
        char resp;
        scanf(" %c", &resp);
        if (toupper(resp) == 'S') {
            for (int i = 0; expressao_posfixa[i]; i++) {
                if (isalpha(expressao_posfixa[i])) {
                    int idx = toupper(expressao_posfixa[i]) - 'A';
                    if (!gv->definido[idx]) {
                        float val;
                        printf("Digite o valor para %c: ", toupper(expressao_posfixa[i]));
                        scanf("%f", &val);
                        definir_variavel(gv, expressao_posfixa[i], val);
                    }
                }
            }
            return true;
        } else {
            return false;
        }
    }
    return true;
}

void exibir_menu_principal() {
    printf("\n=============================\n");
    printf("     MENU DE EXPRESSOES\n");
    printf("=============================\n");
    printf(" 1. Entrar com Expressao Infixa\n");
    printf(" 2. Definir Variaveis da Expressao\n");
    printf(" 3. Calcular Resultado\n");
    printf(" 0. Sair\n");
    printf("-----------------------------\n");
    printf(" Escolha: ");
}

void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

bool confirmar_saida() {
    char resp;
    printf("\nTem certeza que deseja sair? (S/N): ");
    scanf(" %c", &resp);
    return (toupper(resp) == 'S');
}
