# Calculadora de Expressões Aritméticas (Pilha Dinâmica)

Este projeto é uma solução computacional em C que utiliza uma **Pilha** (baseada em vetor com limite fixo) para converter expressões matemáticas do formato **infixo** para **pós-fixo** e, em seguida, calcular o valor numérico da expressão utilizando variáveis definidas pelo usuário.

## 🚀 Funcionalidades

- **Refatoração de Pilha Multi-tipo:** Pilha capaz de armazenar tanto caracteres (operadores) quanto números reais (operandos/resultados) usando `union`.
- **Parser Infixo para Pós-fixo:** Algoritmo baseado em *Shunting-Yard* para conversão de expressões.
- **Validação de Entrada:** Restrição rigorosa para aceitar apenas variáveis alfabéticas (A-Z) e operadores, impedindo números diretos na expressão conforme os requisitos.
- **Gerenciador de Variáveis:** Sistema inteligente que mapeia as 26 letras do alfabeto e gerencia seus valores.
- **Interface Interativa:** Menu com limpeza de tela, confirmação de saída e validação robusta de entradas.
- **Verificação de Pendências:** O sistema identifica variáveis não definidas antes do cálculo e solicita os valores automaticamente.

## 📁 Estrutura do Projeto

```text
pilha/
├── main.c                # Ponto de entrada e loop do menu
├── arquivos c/
│   ├── pilha.c           # Implementação da estrutura de dados Pilha
│   ├── parser.c          # Lógica de conversão e cálculo (Solver)
│   └── menu.c            # Funções de interface e gerenciamento de variáveis
└── arquivos h/
    ├── pilha.h           # Definições da Pilha e itemp (union)
    ├── parser.h          # Protótipos das funções matemáticas
    └── menu.h            # Estruturas do gerenciador de variáveis
```

## 🛠️ Como Compilar e Executar

Para compilar o projeto em ambiente Windows/Linux com GCC:

```bash
gcc main.c "arquivos c/pilha.c" "arquivos c/parser.c" "arquivos c/menu.c" -o calculadora -I"./arquivos h"
```

Para executar:
```bash
./calculadora
```

## 📝 Regras de Uso

1. **Entrar com Expressão:** Utilize apenas letras (A-Z), operadores (`+`, `-`, `*`, `/`) e parênteses. 
   * Exemplo válido: `(A+B)*(C/D)`
   * Exemplo inválido: `10 + 5`
2. **Definir Variáveis:** Você pode definir os valores previamente (opção 2) ou o sistema perguntará automaticamente na hora do cálculo (opção 3) se detectar variáveis faltando.
3. **Pausas:** O sistema limpa a tela após as interações para manter a organização; pressione Enter quando solicitado para prosseguir.
4. **Saída Forçada:** O menu aceita o código `-1A` para encerramento imediato.

## 🎓 Requisitos do Projeto Atendidos

- [x] Pilha construída sobre vetor.
- [x] Conversão Infixa -> Pós-fixa.
- [x] Tratamento de parênteses.
- [x] Avaliação da expressão pós-fixa.
- [x] Recebimento de valores numéricos para variáveis alfabéticas.
