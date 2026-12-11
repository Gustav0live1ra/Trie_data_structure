# Projeto Final — Estrutura de Dados I 

**Algoritmo escolhido:** Trie (árvore de prefixos), algoritmo 14  
**Nome:** _Gustavo da Silva Oliveira_  

## O que o programa faz

Carrega uma lista de palavras numa trie e, para cada prefixo consultado, lista em
**ordem alfabética** todas as palavras que começam com ele (como no autocompletar de um
teclado de celular). A consulta com `*` lista todas as palavras armazenadas.

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `Trie.h` | Interface do TAD (protótipos e tipo opaco `Trie`) |
| `Trie.c` | Implementação da trie |
| `main.c` | Programa que lê a entrada e usa o TAD |

O código foi escrito por mim. Nenhum código do repositório `exemplosed1` foi reaproveitado.

## Como compilar

```bash
gcc -Wall -Wextra -o programa main.c Trie.c
```

## Como executar

Digitando a entrada no teclado:

```bash
./programa          # Linux/macOS/Git Bash
.\programa.exe      # Windows (PowerShell ou cmd)
```

Ou a partir de um arquivo de entrada:

```bash
./programa < entrada.txt                       # Linux/macOS/Git Bash
Get-Content entrada.txt | .\programa.exe       # PowerShell
```

## Formato da entrada

```
N
palavra_1 palavra_2 ... palavra_N
Q
prefixo_1 prefixo_2 ... prefixo_Q
```

- `N`: quantidade de palavras a carregar. Em seguida, as `N` palavras, separadas por espaço ou quebra de linha.
- `Q`: quantidade de prefixos a consultar. Em seguida, os `Q` prefixos, separados por espaço ou quebra de linha.
- O prefixo especial `*` significa "prefixo vazio": lista **todas** as palavras da trie.

### Exemplo de entrada

```
10
cavalo cachorro misto navio cabelo nando mistura gato gatinho gatão
6
ca mist gg gat na *
```

### Saída esperada

```
palavra invalida: gatão
-Prefixo 'ca':
    cabelo
    cachorro
    cavalo
-Prefixo 'mist':
    misto
    mistura
-Prefixo 'gg':
    Nenhuma palavra encontrada
-Prefixo 'gat':
    gatinho
    gato
-Prefixo 'na':
    nando
    navio
-Prefixo '':
    cabelo
    cachorro
    cavalo
    gatinho
    gato
    misto
    mistura
    nando
    navio
```

(`gatão` é recusada por conter um caractere fora de `a`–`z`. O prefixo `*` aparece como `''` no título do bloco.)

## Convenções adotadas

**Alfabeto e validação**
- Só são aceitas letras de `a` a `z`. Qualquer outro caractere (acentos, números, hífen etc.) torna a palavra inválida.
- Maiúsculas são convertidas para minúsculas na `main` antes de inserir ou consultar (`Casa` vira `casa`).
- Palavra ou prefixo inválido é **ignorado, com um aviso** (`palavra invalida: ...` / `prefixo invalido: ...`), e a leitura continua.
- A palavra vazia não é inserida.
- Cada palavra ou prefixo lido tem no máximo **255 caracteres**; palavras maiores são cortadas em pedaços pelo `scanf`.

**Estrutura da trie**
- Cada nó tem um vetor de 26 ponteiros para filhos (a posição `letra - 'a'` identifica a letra) e uma flag `end_flag` que marca o fim de uma palavra.
- O nó **não guarda o caractere**: a letra é determinada pela posição no vetor do pai.
- Existe uma **única raiz**, que representa a palavra vazia. Ela não guarda letra, e a primeira letra de cada palavra é um filho dela.
- Palavras com prefixo em comum compartilham o mesmo caminho. A flag é o que diferencia prefixo de palavra (`ca` é prefixo de `casa`, mas não é palavra, a menos que seja inserida).

**Consulta**
- A busca desce pelo caminho do prefixo. Se ele não existir, nada é listado. Se existir, uma DFS recursiva percorre os filhos de `a` a `z`, então as palavras **saem em ordem alfabética sem precisar ordenar**.
- Se o próprio prefixo for uma palavra, ele também aparece na listagem (por exemplo, `rio` ao consultar `rio` quando `rio` e `rios` foram inseridas).
- A listagem usa um buffer dinâmico que guarda a palavra sendo montada. Ele começa com o tamanho do prefixo (ou 16, se o prefixo for vazio) e **dobra de tamanho com `realloc`** quando enche.
- Palavras repetidas são inseridas normalmente e não duplicam a saída.

**Retornos do TAD**
- `insere_Trie` devolve 1 se inseriu e 0 se a trie for `NULL`, a palavra for vazia ou faltar memória.
- `lista_prefixo_Trie` devolve 1 se o prefixo existe (e as palavras foram impressas) e 0 caso contrário.

## Interface do TAD (`Trie.h`)

| Função | Descrição |
|---|---|
| `Trie* cria_Trie()` | Cria uma trie vazia (só a raiz); devolve `NULL` se faltar memória |
| `int insere_Trie(Trie*, const char*)` | Insere uma palavra |
| `int lista_prefixo_Trie(Trie*, const char*)` | Imprime as palavras que começam com o prefixo |
| `int palavra_valida(const char*)` | Confere se a string só tem letras de `a` a `z` |
| `void libera_Trie(Trie*)` | Libera todos os nós (recursivo, filhos antes do pai) |

## Complexidade

Seja `L` o tamanho da palavra, `P` o tamanho do prefixo e `M` o número de nós da subárvore do prefixo.

| Operação | Tempo |
|---|---|
| Inserir uma palavra | `O(L)` |
| Listar por prefixo | `O(P + 26·M)` |
| Liberar a trie | `O(total de nós)` |

- Inserção: um passo por letra, com acesso direto ao filho pelo índice `letra - 'a'`. O tempo **não depende de quantas palavras já estão guardadas**.
- Listagem: `O(P)` para descer até o nó do prefixo, mais uma visita a cada nó da subárvore, que olha os 26 filhos. Como `M` é no máximo a soma dos tamanhos das palavras listadas, o custo cresce com o tamanho da saída.
- **Memória:** cada nó ocupa cerca de 216 bytes (26 ponteiros de 8 bytes mais a flag, em 64 bits), e a trie tem no máximo (total de letras inseridas + 1) nós. É o preço de ter acesso direto aos filhos. Uma alternativa seria guardar os filhos numa lista encadeada, gastando menos memória porém ficando mais lenta.