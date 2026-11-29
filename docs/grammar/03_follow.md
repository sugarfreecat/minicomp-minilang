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