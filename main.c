#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "arquivos h/pilha.h"
#include "arquivos h/parser.h"
#include "arquivos h/menu.h"

void limpar_buffer_main() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    char infixa[256] = "";
    char posfixa_str[256] = "";
    GerenciadorVariaveis gv;
    char entrada_menu[16];
    int opcao;

    inicializar_gerenciador(&gv);
    limpar_tela();

    while (1) {
        exibir_menu_principal();
        
        if (!fgets(entrada_menu, sizeof(entrada_menu), stdin)) break;
        entrada_menu[strcspn(entrada_menu, "\n")] = 0;

        // Código especial de saída forçada
        if (strcmp(entrada_menu, "-1A") == 0) {
            printf("Saida forcada detectada. Encerrando...\n");
            break;
        }

        // Tenta converter para número
        char *endptr;
        opcao = (int)strtol(entrada_menu, &endptr, 10);

        // Se a entrada for vazia ou não for um número válido (e não for o código especial)
        if (entrada_menu[0] == '\0' || *endptr != '\0') {
            printf("\n>>> Erro: Entrada invalida. Digite um numero do menu ou '-1A' para sair.\n");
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
                    posfixa_str[0] = '\0';
                }
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                limpar_tela();
                break;

            case 2: {
                definir_todas_as_variaveis(&gv, posfixa_str);
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                limpar_tela();
                break;
            }

            case 3:
                if (strlen(posfixa_str) == 0) {
                    printf("\nErro: Entre com uma expressao primeiro (Opcao 1).\n");
                } else {
                    if (verificar_e_pedir_variaveis(&gv, posfixa_str)) {
                        float resultado = avaliar_posfixa(posfixa_str, &gv);
                        printf("\n>>> RESULTADO FINAL: %.2f <<<\n", resultado);
                    } else {
                        printf("\nCalculo cancelado.\n");
                    }
                }
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                limpar_tela();
                break;

            default:
                printf("\n>>> Opcao %d invalida. Tente novamente.\n", opcao);
        }
    }

    printf("Programa encerrado.\n");
    return 0;
}
