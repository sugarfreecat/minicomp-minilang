FIRST(fator) = { ID, NUMBER }

FIRST(termo) = { ID, NUMBER, LPAREN }

FIRST(expr_simples) = {ID, NUMBER, LPAREN}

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