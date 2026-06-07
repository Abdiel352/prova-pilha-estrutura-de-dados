# Projeto: Avaliador de Expressões Aritméticas (Pilha)

Este projeto consiste em uma solução computacional desenvolvida em linguagem C para a conversão de expressões aritméticas do formato **Infixo** para **Pós-fixo** (Notação Polonesa Reversa) e sua posterior avaliação numérica (Solver). O sistema utiliza uma estrutura de dados de **Pilha** baseada em vetor dinâmico.

**Aluno:** Abdiel A. Gouveia Silva  
**Disciplina:** Estrutura de Dados  
**Data de Entrega:** 07/06/2026

---

## 🚀 Funcionalidades e Critérios Atendidos

### 1. Conversão Infixa para Pós-fixa (Parser)
O programa recebe uma expressão matemática com variáveis alfabéticas (A-Z) e a converte utilizando o algoritmo de Shunting-yard, respeitando a prioridade dos operadores e o uso de parênteses.

### 2. Avaliação de Expressão (Solver)
Após a conversão, o usuário pode definir valores numéricos (`float`) para as variáveis. O programa utiliza uma pilha de números reais para calcular o resultado final da expressão pós-fixa.

### 3. Sistema de Menu Interativo
O `main.c` foi refatorado para ser minimalista, delegando o controle ao `menu.c`. O menu principal exibe a expressão atual em memória e fornece instruções claras de uso.

### 4. Tratamento de Erros e Validação
Um dos pontos fortes deste projeto é a robustez. O sistema valida:
- Parênteses não balanceados ou invertidos.
- Falta de operadores entre operandos (ex: `AB` -> `A*B`).
- Falta de operandos para operadores binários (ex: `A+*B` ou `A+`).
- Uso de caracteres inválidos ou números diretos (o requisito pede variáveis).

### 5. Inovação: Operadores Avançados e Auto-Sugestão
Como diferencial tecnológico, foram implementadas as seguintes melhorias:
- **Novos Operadores:** Suporte para Potenciação (`^`) e Radiciação (`#`).
- **Sistema de Auto-Sugestão:** Caso o usuário digite uma expressão com erros comuns, o sistema analisa a intenção e propõe uma correção (ex: fecha parênteses esquecidos ou insere multiplicações implícitas), permitindo que o usuário aceite a sugestão com um clique.

---

## 🛠 Estrutura do Projeto

O código está organizado seguindo padrões de código limpo e modularização:

- **/ (Raiz):** `main.c` (Ponto de entrada).
- **/arquivos h/:** Cabeçalhos (`.h`) com prototipação e definições de estruturas.
- **/arquivos c/:** Implementações (`.c`) das lógicas de pilha, parser e menu.

---

## 💻 Como Compilar e Executar

Para compilar o projeto, utilize o `gcc` garantindo o link com a biblioteca matemática (`-lm`):

```bash
gcc -o pilha main.c "arquivos c/pilha.c" "arquivos c/parser.c" "arquivos c/menu.c" -lm
```

Para executar:
```bash
./pilha
```

---

## 📝 Operadores Suportados

| Símbolo | Operação | Exemplo |
| :---: | :--- | :--- |
| `+` | Adição | `A + B` |
| `-` | Subtração | `A - B` |
| `*` | Multiplicação | `A * B` |
| `/` | Divisão | `A / B` |
| `^` | Potenciação | `A ^ B` (A elevado a B) |
| `#` | Radiciação | `A # B` (Raiz B-ésima de A) |

---

## ✅ Resumo dos Critérios Técnicos
- **Pilha:** Implementada sobre vetor conforme solicitado.
- **Modularização:** Arquivos espelhos `.c` e `.h` devidamente prototipados.
- **Tipos de Dados:** Processamento total em `float` (ponto flutuante).
- **Interface:** Limpeza de tela, menus claros e informativos.
