# Gramática da MiniLang — Correspondência com JFLAP

## 1. Objetivo

Este documento apresenta a gramática da linguagem MiniLang utilizada no projeto MiniComp, traduzindo a representação simplificada adotada no JFLAP para os nomes originais dos símbolos não-terminais e terminais.

A simplificação foi necessária porque a versão do JFLAP utilizada no projeto apresenta limitações para trabalhar com símbolos compostos por múltiplos caracteres.

Para contornar essa limitação, adotei a seguinte convenção:

- **Letras maiúsculas:** representam símbolos não-terminais.
- **Letras minúsculas:** representam símbolos terminais.
- **λ:** representa a produção vazia (ε).

Essa alteração modifica apenas a representação dos símbolos no JFLAP, não a estrutura da linguagem MiniLang.

## 2. Correspondência dos símbolos não-terminais

| JFLAP | Nome original | Significado |
|---|---|---|
| P | programa | Programa |
| B | bloco | Bloco de instruções |
| L | linhas | Sequência de linhas |
| M | linhas' | Continuação das linhas |
| R | linha | Linha de comando |
| C | comando | Comando |
| A | atrib | Atribuição |
| I | io | Entrada e saída |
| K | controle | Estrutura de controle |
| F | condicional | Estrutura condicional |
| N | condicional' | Continuação opcional do condicional |
| W | loop | Laço de repetição |
| E | expr | Expressão |
| T | expr' | Continuação da expressão |
| S | expr_simples | Expressão simples |
| X | expr_simples' | Continuação da expressão simples |
| V | termo | Termo |
| G | fator | Fator |
| Q | relacional | Expressão relacional |
| J | relop | Operador relacional |

## 3. Correspondência dos símbolos terminais

| JFLAP | Símbolo original | Significado |
|---|---|---|
| p | `program` | Palavra reservada de início do programa |
| d | `id` | Identificador |
| c | `:` | Dois-pontos |
| t | `.` | Ponto final |
| b | `begin` | Início de um bloco |
| e | `end` | Fim de um bloco |
| s | `;` | Ponto e vírgula |
| a | `=` | Operador de atribuição |
| j | `read` | Comando de leitura |
| z | `write` | Comando de escrita |
| r | `(` | Parêntese esquerdo |
| h | `)` | Parêntese direito |
| i | `if` | Estrutura condicional |
| f | `then` | Palavra reservada do condicional |
| k | `else` | Alternativa do condicional |
| w | `while` | Laço de repetição |
| o | `do` | Palavra reservada do laço |
| u | `+` | Adição |
| m | `-` | Subtração |
| x | `*` | Multiplicação |
| v | `/` | Divisão |
| q | `==` | Igualdade |
| l | `<` | Menor que |
| g | `>` | Maior que |
| n | `num` | Número |

**Observação:** Os símbolos `id` e `num` representam categorias de tokens reconhecidas pelo Lexer. Suas estruturas internas, como a formação de identificadores e números, são tratadas na análise léxica, não sendo necessário expandi-las nesta gramática sintática.

## 4. Gramática completa da MiniLang

A seguir está a gramática completa, traduzida para a nomenclatura original.

### 4.1. Estrutura do programa

```text
programa → program id : bloco .

bloco → begin linhas end

linhas → linha linhas'

linhas' → linha linhas'
linhas' → ε

linha → comando ;
```

### 4.2. Comandos

```text
comando → atrib
comando → io
comando → controle
comando → ε
```

### 4.3. Atribuição e entrada/saída

```text
atrib → id = expr

io → read ( id )
io → write ( expr )
```

### 4.4. Estruturas de controle

```text
controle → condicional
controle → loop

condicional → if relacional then bloco condicional'

condicional' → else bloco
condicional' → ε

loop → while relacional do bloco
```

### 4.5. Expressões aritméticas

```text
expr → expr_simples expr'

expr' → + expr
expr' → - expr
expr' → ε

expr_simples → termo expr_simples'

expr_simples' → * expr_simples
expr_simples' → / expr_simples
expr_simples' → ε
```

### 4.6. Termos e fatores

```text
termo → fator
termo → ( expr )

fator → id
fator → num
```

### 4.7. Expressões relacionais

```text
relacional → expr relop expr

relop → ==
relop → <
relop → >
```

As produções acima reproduzem a gramática formal da seção 2 do PDF. A
seção 6.1 permite omitir `;` após o último comando de um bloco; o Parser
aceita essa exceção apenas antes de `END`. A gramática JFLAP continua
representando a produção formal `linha → comando ;`.

## 5. Transformações aplicadas

A gramática utilizada no JFLAP considera as transformações estabelecidas pelo professor e a transformação adicional documentada no arquivo `01_grammar_transformations.md`.

As seguintes estruturas foram preservadas:

- **Expressões aritméticas:** utilização dos auxiliares `expr'` e `expr_simples'`, conforme as transformações do professor.
- **Condicionais:** fatoração da estrutura `if`, utilizando `condicional'` para representar a presença ou ausência de `else`.
- **Sequência de linhas:** fatoração adicional de `linhas`, utilizando `linhas'` para representar a repetição de linhas ou seu encerramento.

## 6. Convenção e utilização no projeto

A representação simplificada é utilizada exclusivamente para facilitar a manipulação da gramática no JFLAP.

A nomenclatura original será utilizada na documentação técnica do MiniComp, na implementação do parser e nas explicações das regras gramaticais.

Dessa maneira, mantemos a correspondência entre:

1. A especificação original da linguagem MiniLang.
2. A gramática simplificada cadastrada no JFLAP.
3. A implementação do analisador sintático em C++.

**Símbolo inicial da gramática:** `programa` (representado por `P` no JFLAP).