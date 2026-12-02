# MiniComp

MiniComp é um front-end LL(1) e interpretador para a linguagem didática
MiniLang, implementado em C++17. O fluxo do programa é:

```text
arquivo MiniLang -> Lexer -> Parser -> AST -> Interpreter
```

O Parser constrói a AST; o Interpreter executa essa mesma árvore depois que
as análises léxica e sintática terminam com sucesso.

## Requisitos

As instruções abaixo são para Windows com MSYS2/MinGW UCRT64:

- `g++` com suporte a C++17;
- `mingw32-make`;
- Windows PowerShell (`powershell`), usado pelos testes de integração da CLI.

Se o MSYS2 ainda não estiver instalado, siga as instruções oficiais em
[msys2.org](https://www.msys2.org/). Abra o terminal **MSYS2 UCRT64** e instale
o compilador e o Make com:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make
```

Depois, abra o PowerShell na raiz do repositório para executar os comandos
abaixo.

Se as ferramentas do MSYS2 ainda não estiverem no `PATH` do PowerShell, ajuste-o
para a instalação local. Para a instalação padrão em `C:\msys64`:

```powershell
$env:Path = 'C:\msys64\ucrt64\bin;C:\msys64\usr\bin;' + $env:Path
```

Abra o terminal na raiz do repositório. No Windows, o Makefile seleciona
`cmd.exe` automaticamente; não é necessário passar `SHELL=cmd.exe`.

## Build

Compile o executável:

```powershell
mingw32-make all
```

O binário será criado em `build\MiniComp.exe`.

Para remover os objetos e executáveis gerados:

```powershell
mingw32-make clean
```

## Uso da CLI

Execute um arquivo MiniLang:

```powershell
.\build\MiniComp.exe examples\hello.minilang
```

A CLI exibe o resultado da análise léxica e sintática, imprime a AST e, em
seguida, mostra a saída do programa sob `=== Program output ===`. Comandos
`read` consomem inteiros de `stdin`; o programa não exibe prompts próprios.

Para ativar o rastreamento, coloque `--trace` antes do caminho do arquivo:

```powershell
.\build\MiniComp.exe --trace examples\factorial.minilang
```

O trace é enviado a `stderr`, separado da saída produzida pelo programa em
`stdout`.

### Códigos de saída

- `0`: análise e execução concluídas;
- `1`: erro ao abrir/ler o arquivo, erro léxico ou sintático, ou erro de
  execução;
- `2`: uso incorreto da CLI.

## MiniLang suportada

- Programa no formato `program nome: begin ... end.`;
- identificadores iniciados por letra minúscula, seguidos de letras minúsculas
  ou dígitos;
- inteiros não negativos no intervalo `0..2147483647`;
- comentários de linha iniciados por `//`;
- atribuição, `read`, `write`, `if`/`else` e `while`;
- operadores aritméticos `+`, `-`, `*`, `/` e relacionais `==`, `<`, `>`;
- variáveis globais, inicializadas com zero quando usadas pela primeira vez.

Os blocos de `if`, `else` e `while` usam `begin`/`end`. O `;` separa comandos e
pode ser omitido após o último comando de cada bloco, conforme a seção 6.1 da
especificação. A linguagem diferencia maiúsculas de minúsculas e não aceita
`_` em identificadores.

O Interpreter usa divisão inteira, rejeita divisão por zero e informa erro
quando um resultado fica fora do intervalo numérico suportado. A tabela global
aceita até 26 variáveis distintas. A linguagem não inclui arrays, funções,
procedimentos ou declarações explícitas de variáveis.

## Exemplos

Os exemplos estão na pasta [`examples/`](examples/):

| Arquivo | Comportamento | Entrada de exemplo | Resultado |
|---|---|---|---|
| [hello.minilang](examples/hello.minilang) | Soma e escreve valores constantes | nenhuma | `30` |
| [factorial.minilang](examples/factorial.minilang) | Calcula fatorial | `5` | `120` |
| [maximum.minilang](examples/maximum.minilang) | Escreve o maior de dois valores | `7`, `3` | `7` |
| [sum_until_zero.minilang](examples/sum_until_zero.minilang) | Soma valores até ler zero | `5`, `3`, `2`, `0` | `10` |
| [syntax_error.minilang](examples/syntax_error.minilang) | Demonstra erro sintático | nenhuma | erro com linha e coluna |

Para digitar a entrada interativamente, execute o programa e informe os valores
quando ele aguardar. Também é possível fornecer entradas pelo pipeline do
PowerShell:

```powershell
'5' | .\build\MiniComp.exe examples\factorial.minilang
@('7', '3') | .\build\MiniComp.exe examples\maximum.minilang
@('5', '3', '2', '0') | .\build\MiniComp.exe examples\sum_until_zero.minilang
```

Os resultados numéricos aparecem depois do cabeçalho `=== Program output ===`.

## Testes

Compile e execute a suíte completa com:

```powershell
mingw32-make test
```

O alvo compila e executa os testes C++ do Lexer, Parser, AST e Interpreter,
além dos testes de integração da CLI em [`tests/cli/`](tests/cli/). Eles
verificam erros léxicos, sintáticos e de execução, além de entrada e saída
padrão.

Para compilar um executável sem executar os testes:

```powershell
mingw32-make all
```
