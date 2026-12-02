## FIRST

> Estes conjuntos correspondem à gramática formal da seção 2 do PDF. A
> implementação também aplica a exceção contextual da seção 6.1 para
> omitir `;` somente antes de `END`; essa exceção não está modelada nesta
> tabela.

FIRST(programa) = { PROGRAM }

FIRST(bloco) = { BEGIN }

FIRST(fator) = { ID, NUMBER }

FIRST(termo) = { ID, NUMBER, LPAREN }

FIRST(expr_simples) = { ID, NUMBER, LPAREN }

FIRST(expr_simples') = { TIMES, DIVIDE, ε }

FIRST(expr') = { PLUS, MINUS, ε }

FIRST(expr) = { ID, NUMBER, LPAREN }

FIRST(relop) = { EQ, LT, GT }

FIRST(relacional) = { ID, NUMBER, LPAREN }

FIRST(condicional') = { ELSE, ε }

FIRST(condicional) = { IF }

FIRST(loop) = { WHILE }

FIRST(controle) = { IF, WHILE }

FIRST(io) = { READ, WRITE }

FIRST(atrib) = { ID }

FIRST(comando) = { ID, READ, WRITE, IF, WHILE, ε }

FIRST(linha) = { ID, READ, WRITE, IF, WHILE, SEMI }

FIRST(linhas) = { ID, READ, WRITE, IF, WHILE, SEMI }

FIRST(linhas') = { ID, READ, WRITE, IF, WHILE, SEMI, ε }

## FOLLOW

FOLLOW(atrib) = { SEMI }

FOLLOW(bloco) = { SEMI, DOT, ELSE }

FOLLOW(comando) = { SEMI }

FOLLOW(expr) = { EQ, SEMI, THEN, GT, RPAREN, LT, DO }

FOLLOW(condicional) = { SEMI }

FOLLOW(fator) = { EQ, SEMI, PLUS, DIVIDE, THEN, GT, RPAREN, TIMES, LT, MINUS, DO }

FOLLOW(io) = { SEMI }

FOLLOW(relop) = { LPAREN, ID, NUMBER }

FOLLOW(controle) = { SEMI }

FOLLOW(linhas) = { END }

FOLLOW(linhas') = { END }

FOLLOW(condicional') = { SEMI }

FOLLOW(programa) = { $ }

FOLLOW(relacional) = { THEN, DO }

FOLLOW(linha) = { SEMI, ID, END, WHILE, IF, READ, WRITE }

FOLLOW(expr_simples) = { EQ, SEMI, PLUS, THEN, GT, RPAREN, LT, MINUS, DO }

FOLLOW(expr') = { EQ, SEMI, THEN, GT, RPAREN, LT, DO }

FOLLOW(termo) = { EQ, SEMI, PLUS, DIVIDE, THEN, GT, RPAREN, TIMES, LT, MINUS, DO }

FOLLOW(loop) = { SEMI }

FOLLOW(expr_simples') = { EQ, SEMI, PLUS, THEN, GT, RPAREN, LT, MINUS, DO }