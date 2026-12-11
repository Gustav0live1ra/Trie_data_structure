#ifndef TRIE_H
#define TRIE_H

typedef struct trie Trie;

Trie* cria_Trie(); //Cria uma Trie vazia. Devolve NULL se faltar memória.
int insere_Trie(Trie* tr, const char* str); //Insere uma string na Trie. Retorna 0 se a palavra for vazia ou se a Trie for NULL.
int lista_prefixo_Trie(Trie* tr, const char* prefixo); //Imprime as palavras contidas na Trie que começam com o prefixo. Retorna 0 se não tiver nenhuma palavra na Trie com o prefixo passado.
int palavra_valida(const char* str); //Confere se todas as letra da palavra pertencem ao alfabeto minúsculo, caso contrário retorna 0. Deve ser chamada antes de insere_Trie e lista_prefixo_Trie.
void libera_Trie(Trie* tr); //Libera todos os nós (palavras) da Trie, incluindo o nó raiz.

#endif