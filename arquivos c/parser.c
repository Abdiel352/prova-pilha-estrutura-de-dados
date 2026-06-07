/******************************************************************************
 * IFMT - Instituto Federal de Educacao, Ciencia e Tecnologia de Mato Grosso
 * Disciplina: Estrutura de Dados
 * Descricao: Lógica de conversao infixa-posfixa, avaliacao e auto-sugestao.
 * Aluno: Abdiel A. Gouveia Silva
 * Data de Entrega: 07/06/2026
 ******************************************************************************/

#include "../arquivos h/parser.h"
#include "../arquivos h/pilha.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

int prio(char o) {
    switch (o) {
        case '(': return 0;
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
        case '^':
        case '#': return 3;
    }
    return -1;
}

bool gerar_sugestao(const char *original, char *sugestao) {
    int j = 0;
    int paren = 0;
    char prev = '\0';

    for (int i = 0; original[i]; i++) {
        char c = toupper((unsigned char)original[i]);
        if (isspace(original[i])) continue;

        if (c == '(') {
            if (prev != '\0' && (isalpha(prev) || prev == ')')) {
                sugestao[j++] = '*';
            }
            paren++;
        } else if (c == ')') {
            paren--;
            if (paren < 0) return false;
        } else if (isalpha(c)) {
            if (prev != '\0' && (isalpha(prev) || prev == ')')) {
                sugestao[j++] = '*';
            }
        } else if (strchr("+-*/^#", c)) {
            // Operador valido
        } else {
            return false;
        }
        sugestao[j++] = c;
        prev = c;
    }

    if (prev != '\0' && strchr("+-*/^#", prev)) {
        return false;
    }

    while (paren > 0) {
        sugestao[j++] = ')';
        paren--;
    }
    sugestao[j] = '\0';

    char orig_no_space[256];
    int k = 0;
    for (int i = 0; original[i]; i++) {
        if (!isspace((unsigned char)original[i])) {
            orig_no_space[k++] = toupper((unsigned char)original[i]);
        }
    }
    orig_no_space[k] = '\0';

    if (strcmp(orig_no_space, sugestao) == 0) {
        return false;
    }

    return true;
}

int expressao_valida(const char *e) {
    int paren = 0;
    bool espera_operando = true;
    bool ultimo_foi_abre_paren = false;

    for (int i = 0; e[i]; i++) {
        if (isspace(e[i])) continue;

        if (e[i] == '(') {
            paren++;
            espera_operando = true;
            ultimo_foi_abre_paren = true;
        } else if (e[i] == ')') {
            paren--;
            if (paren < 0) {
                printf("Erro: Parenteses fechado sem ter sido aberto.\n");
                return 0;
            }
            if (espera_operando && !ultimo_foi_abre_paren) {
                printf("Erro: Operador sem operando antes do ')'.\n");
                return 0;
            }
            if (ultimo_foi_abre_paren) {
                printf("Erro: Parenteses vazios '()'.\n");
                return 0;
            }
            espera_operando = false;
            ultimo_foi_abre_paren = false;
        } else if (isalpha(e[i])) {
            if (!espera_operando) {
                printf("Erro: Falta um operador entre operandos (ex: 'AB' deveria ser 'A*B').\n");
                return 0;
            }
            espera_operando = false;
            ultimo_foi_abre_paren = false;
        } else if (strchr("+-*/^#", e[i])) {
            if (espera_operando) {
                printf("Erro: Operador '%c' em local invalido (falta operando anterior).\n", e[i]);
                return 0;
            }
            espera_operando = true;
            ultimo_foi_abre_paren = false;
        }
    }

    if (paren != 0) {
        printf("Erro: Parenteses nao balanceados (faltou fechar algum).\n");
        return 0;
    }

    if (espera_operando) {
        printf("Erro: A expressao termina de forma incompleta (esperava um operando).\n");
        return 0;
    }

    return 1;
}

char* posfixa(char *e) {
    static char s[256];
    int j = 0;

    for (int i = 0; e[i]; i++) {
        if (isspace(e[i])) continue;
        if (isdigit(e[i])) {
            printf("Erro: A expressao deve conter apenas VARIAVEIS (A-Z). Numeros diretos nao sao permitidos.\n");
            return NULL;
        }
        if (!isalnum(e[i]) && !strchr("+-*/()^#", e[i])) {
            printf("Erro: Caractere invalido na expressao: %c\n", e[i]);
            return NULL;
        }
    }

    if (!expressao_valida(e)) {
        return NULL;
    }

    Pilha p = criar(256);

    for (int i = 0; e[i]; i++) {
        if (isspace(e[i])) continue;

        if (e[i] == '(') {
            empilhar(p, item_char('('));
        } else if (isalpha(e[i])) {
            s[j++] = e[i];
        } else if (strchr("+-*/^#", e[i])) {
            s[j++] = ' ';
            while (!vazia(p) && prio(topo(p).valor.c) >= prio(e[i])) {
                s[j++] = desempilhar(p).valor.c;
                s[j++] = ' ';
            }
            empilhar(p, item_char(e[i]));
        } else if (e[i] == ')') {
            while (!vazia(p) && topo(p).valor.c != '(') {
                s[j++] = ' ';
                s[j++] = desempilhar(p).valor.c;
            }
            if (!vazia(p)) desempilhar(p);
        }
    }

    while (!vazia(p)) {
        s[j++] = ' ';
        s[j++] = desempilhar(p).valor.c;
    }
    s[j] = '\0';
    destruir(&p);
    return s;
}

float avaliar_posfixa(char *e, GerenciadorVariaveis *gv) {
    Pilha p = criar(256);

    for (int i = 0; e[i]; i++) {
        if (isspace(e[i])) continue;

        if (isalpha(e[i])) {
            int idx = toupper(e[i]) - 'A';
            empilhar(p, item_float(gv->valores[idx]));
        } else if (isdigit(e[i])) {
            char buffer[16];
            int b = 0;
            while (isdigit(e[i]) || e[i] == '.') buffer[b++] = e[i++];
            i--;
            buffer[b] = '\0';
            empilhar(p, item_float(atof(buffer)));
        } else if (strchr("+-*/^#", e[i])) {
            float y = desempilhar(p).valor.f;
            float x = desempilhar(p).valor.f;
            switch (e[i]) {
                case '+': empilhar(p, item_float(x + y)); break;
                case '-': empilhar(p, item_float(x - y)); break;
                case '*': empilhar(p, item_float(x * y)); break;
                case '/': empilhar(p, item_float(x / y)); break;
                case '^': empilhar(p, item_float(pow(x, y))); break;
                case '#': empilhar(p, item_float(pow(x, 1.0 / y))); break;
            }
        }
    }

    float resultado = desempilhar(p).valor.f;
    destruir(&p);
    return resultado;
}
