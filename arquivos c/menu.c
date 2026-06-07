/******************************************************************************
 * IFMT - Instituto Federal de Educacao, Ciencia e Tecnologia de Mato Grosso
 * Disciplina: Estrutura de Dados
 * Descricao: Implementacao das funcoes de menu e gerenciamento de variaveis.
 * Aluno: Abdiel A. Gouveia Silva
 * Data de Entrega: 07/06/2026
 ******************************************************************************/

#include "../arquivos h/menu.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "../arquivos h/parser.h"
#include "../arquivos h/pilha.h"

void inicializar_gerenciador(GerenciadorVariaveis *gv) {
    for (int i = 0; i < 26; i++) {
        gv->definido[i] = false;
        gv->valores[i] = 0.0f;
    }
}

void iniciar_programa() {
    char infixa[256] = "";
    char posfixa_str[256] = "";
    GerenciadorVariaveis gv;
    char entrada_menu[16];
    int opcao;

    inicializar_gerenciador(&gv);
    limpar_tela();

    while (1) {
        exibir_menu_principal(infixa, posfixa_str);
        
        if (!fgets(entrada_menu, sizeof(entrada_menu), stdin)) break;
        entrada_menu[strcspn(entrada_menu, "\n")] = 0;

        char *endptr;
        opcao = (int)strtol(entrada_menu, &endptr, 10);

        if (entrada_menu[0] == '\0' || *endptr != '\0') {
            printf("\n>>> Erro: Entrada invalida. Digite um numero do menu.\n");
            continue;
        }

        if (opcao == 0) {
            if (confirmar_saida()) break;
            limpar_tela();
            continue;
        }

        switch (opcao) {
            case 1:
                printf("\nDigite a expressao infixa: ");
                fgets(infixa, 256, stdin);
                infixa[strcspn(infixa, "\n")] = 0;
                char *temp_pos = posfixa(infixa);
                if (temp_pos != NULL) {
                    strcpy(posfixa_str, temp_pos);
                    printf("\nConvertido para Posfixa: %s\n", posfixa_str);
                } else {
                    char sugestao[256];
                    if (gerar_sugestao(infixa, sugestao)) {
                        printf("\n>>> Dica: A expressao parece conter erros de sintaxe.");
                        printf("\n>>> Voce quis dizer: %s ? (S/N): ", sugestao);
                        char resp;
                        scanf(" %c", &resp);
                        int c; while ((c = getchar()) != '\n' && c != EOF);
                        if (toupper(resp) == 'S') {
                            strcpy(infixa, sugestao);
                            temp_pos = posfixa(infixa);
                            if (temp_pos != NULL) {
                                strcpy(posfixa_str, temp_pos);
                                printf("\nExpressao corrigida e convertida para Posfixa: %s\n", posfixa_str);
                            } else {
                                posfixa_str[0] = '\0';
                                infixa[0] = '\0';
                            }
                        } else {
                            posfixa_str[0] = '\0';
                            infixa[0] = '\0';
                        }
                    } else {
                        posfixa_str[0] = '\0';
                        infixa[0] = '\0';
                    }
                }
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                limpar_tela();
                break;

            case 2:
                if (strlen(posfixa_str) == 0) {
                    printf("\nErro: Entre com uma expressao primeiro (Opcao 1).\n");
                } else {
                    definir_todas_as_variaveis(&gv, posfixa_str);
                }
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                limpar_tela();
                break;

            case 3:
                if (strlen(posfixa_str) == 0) {
                    printf("\nErro: Entre com uma expressao primeiro (Opcao 1).\n");
                } else {
                    if (verificar_e_pedir_variaveis(&gv, posfixa_str)) {
                        float resultado = avaliar_posfixa(posfixa_str, &gv);
                        printf("\n>>> RESULTADO FINAL: %.2f <<<\n", resultado);
                    }
                }
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                limpar_tela();
                break;

            default:
                printf("\n>>> Opcao %d invalida.\n", opcao);
        }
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

    for (int i = 0; expressao_posfixa[i]; i++) {
        if (isalpha(expressao_posfixa[i])) {
            usada[toupper(expressao_posfixa[i]) - 'A'] = true;
        }
    }
    printf("\n--- Definindo valores para as variaveis da expressao ---\n");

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

void exibir_menu_principal(const char *infixa, const char *posfixa) {
    printf("\n======================================================\n");
    printf("                 MENU DE EXPRESSOES\n");
    printf("======================================================\n");
    if (infixa != NULL && strlen(infixa) > 0) {
        printf(" EXPRESSAO ATUAL (Infixa):  %s\n", infixa);
        printf(" EXPRESSAO ATUAL (Posfixa): %s\n", posfixa);
        printf("======================================================\n");
    }
    printf(" OPERADORES SUPORTADOS:\n");
    printf(" [+] Adicao       [-] Subtracao\n");
    printf(" [*] Multiplicacao [/] Divisao\n");
    printf(" [^] Potenciacao  (Ex: A^B = A elevado a B)\n");
    printf(" [#] Radiciacao   (Ex: A#B = Raiz B-esima de A)\n");
    printf("======================================================\n");
    printf(" 1. Entrar com Expressao Infixa\n");
    printf(" 2. Definir Variaveis da Expressao\n");
    printf(" 3. Calcular Resultado\n");
    printf(" 0. Sair\n");
    printf("------------------------------------------------------\n");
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
