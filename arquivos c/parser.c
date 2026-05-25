#include "../arquivos h/parser.h"
#include "../arquivos h/pilha.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

int prio(char o) {
    switch (o) {
        case '(': return 0;
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
    }
    return -1;
}

char* posfixa(char *e) {
    static char s[256];
    int j = 0;
    Pilha p = criar(26); // Limite fixo de 26

    // Validação: permitir apenas variáveis (A-Z), operadores, parênteses e espaços
    for (int i = 0; e[i]; i++) {
        if (isspace(e[i])) continue;
        if (isdigit(e[i])) {
            printf("Erro: A expressao deve conter apenas VARIAVEIS (A-Z). Numeros diretos nao sao permitidos.\n");
            destruir(&p);
            return NULL;
        }
        if (!isalnum(e[i]) && !strchr("+-*/()", e[i])) {
            printf("Erro: Caractere invalido na expressao: %c\n", e[i]);
            destruir(&p);
            return NULL;
        }
    }

    for (int i = 0; e[i]; i++) {
        if (isspace(e[i])) continue;

        if (e[i] == '(') {
            empilhar(p, item_char('('));
        } else if (isalpha(e[i])) { // Apenas letras agora
            s[j++] = e[i];
        } else if (strchr("+-*/", e[i])) {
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
    Pilha p = criar(26); // Limite fixo de 26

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
        } else if (strchr("+-*/", e[i])) {
            float y = desempilhar(p).valor.f;
            float x = desempilhar(p).valor.f;
            switch (e[i]) {
                case '+': empilhar(p, item_float(x + y)); break;
                case '-': empilhar(p, item_float(x - y)); break;
                case '*': empilhar(p, item_float(x * y)); break;
                case '/': empilhar(p, item_float(x / y)); break;
            }
        }
    }

    float resultado = desempilhar(p).valor.f;
    destruir(&p);
    return resultado;
}
