
# Transformações da Gramática MiniLang

Este documento registra as transformações gramaticais aplicadas à linguagem MiniLang durante o desenvolvimento do MiniComp.

O objetivo dessas transformações é facilitar a implementação do parser, adequando a gramática para análise sintática preditiva LL(1), preservando as construções e regras definidas na especificação da linguagem.

As transformações estão organizadas de acordo com sua origem:

- **Transformações definidas na especificação:** simplificações propostas pelo professor no documento oficial da MiniLang.
- **Transformações adicionais:** modificações realizadas durante o desenvolvimento, quando necessárias para resolver problemas identificados na análise sintática ou adequar a gramática ao parser LL(1).

Toda transformação adicional deverá ser documentada, incluindo a gramática original, a gramática resultante, sua justificativa e a validação realizada.

---

## 1. Transformações definidas na especificação

Esta seção documenta as simplificações gramaticais apresentadas na seção 2.2 — Simplificações Aplicadas à Gramática — do documento de especificação da MiniLang.

### 1.1. Eliminação de Recursão à Esquerda

A especificação apresenta simplificações nas produções de expressões aritméticas, utilizando novas produções auxiliares para reorganizar a gramática.

#### Expressões (`expr`)

**Gramática original:**

```text
<expr> → <expr_simples>
       | <expr_simples> '+' <expr>
       | <expr_simples> '-' <expr>
```

**Gramática simplificada:**

```text
<expr> → <expr_simples> <expr'>

<expr'> → '+' <expr>
        | '-' <expr>
        | ε
```

A transformação utiliza o prefixo comum `<expr_simples>` das produções originais, reorganizando as alternativas por meio de uma produção auxiliar `<expr'>`.

A nova produção permite que uma expressão seja formada por uma expressão simples, seguida opcionalmente por uma continuação contendo os operadores de adição ou subtração.

O símbolo `ε` representa uma produção vazia, indicando que a continuação da expressão pode não estar presente.

#### Expressões Simples (`expr_simples`)

**Gramática original:**

```text
<expr_simples> → <termo>
                | <termo> '*' <expr_simples>
                | <termo> '/' <expr_simples>
```

**Gramática simplificada:**

```text
<expr_simples> → <termo> <expr_simples'>

<expr_simples'> → '*' <expr_simples>
                | '/' <expr_simples>
                | ε
```

A transformação utiliza o prefixo comum `<termo>` das produções originais, introduzindo a produção auxiliar `<expr_simples'>`.

A nova estrutura permite que uma expressão simples seja formada por um termo, seguido opcionalmente por uma continuação contendo os operadores de multiplicação ou divisão.

Assim como na transformação de `<expr>`, a produção `ε` permite que a continuação seja encerrada.

---

### 1.2. Fatoração à Esquerda

A especificação também apresenta a fatoração da estrutura condicional, eliminando o prefixo comum entre as alternativas de `<condicional>`.

#### Condicional (`condicional`)

**Gramática original:**

```text
<condicional> → 'if' <relacional> 'then' <bloco>
              | 'if' <relacional> 'then' <bloco> 'else' <bloco>
```

**Gramática fatorada:**

```text
<condicional> → 'if' <relacional> 'then' <bloco> <condicional'>

<condicional'> → 'else' <bloco>
                | ε
```

As duas produções originais de `<condicional>` possuem o mesmo prefixo:

```text
'if' <relacional> 'then' <bloco>
```

A fatoração separa esse prefixo comum e transfere a distinção entre as alternativas para a nova produção auxiliar `<condicional'>`.

Dessa forma, a estrutura condicional passa a conter obrigatoriamente a condição e o bloco principal, seguido opcionalmente por uma continuação correspondente ao bloco `else`.

A produção `ε` permite que a estrutura condicional seja encerrada sem a presença de `else`, preservando a possibilidade de utilização de condicionais sem alternativa.

---

## 2. Transformações adicionais

Esta seção será utilizada para documentar transformações gramaticais que não estão presentes na especificação oficial, mas que eventualmente sejam necessárias durante o desenvolvimento do MiniComp.

Nenhuma transformação adicional deverá ser aplicada sem análise e justificativa.

Cada transformação deverá apresentar:

- A produção original.
- O problema identificado.
- A produção transformada.
- A justificativa para a transformação.
- A validação de sua compatibilidade com a gramática LL(1).

### 2.1. Fatoração à Esquerda de `linhas`

#### Gramática original

A produção `<linhas>` definida na especificação possui duas alternativas:

```text
<linhas> → <linha>
         | <linha> <linhas>
```

#### Gramática Simplificada

```text
<linhas> → <linha> <linhas'>

<linhas'> → <linha> <linhas'> | ε
```

### 2.2. Ponto e vírgula final opcional

A seção 6.1 da especificação permite omitir o ponto e vírgula depois do
último comando de cada bloco, embora a produção formal da seção 2 declare
`<linha> → <comando> ';'`. O Parser segue a regra explícita da seção 6.1:
aceita a omissão somente quando o próximo token é `end`; entre comandos, o
ponto e vírgula continua obrigatório.

Essa exceção contextual não está representada na gramática cadastrada no
JFLAP nem na tabela LL(1), que permanecem uma representação das produções
formais da seção 2.

---

## 3. Considerações

As transformações documentadas neste arquivo têm como objetivo adequar a gramática da MiniLang à implementação do parser, respeitando a especificação oficial da linguagem.

As simplificações propostas pelo professor serão adotadas como referência para a implementação.

Transformações adicionais somente serão realizadas quando houver necessidade identificada durante a análise formal da gramática, sendo documentadas nesta seção para manter a rastreabilidade das decisões de projeto.