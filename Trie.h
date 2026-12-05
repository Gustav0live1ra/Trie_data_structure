#ifndef TRIE_H
#define TRIE_H

typedef struct trie Trie;

Trie* cria_Trie();
int insere_Trie(Trie* tr, char* str);
void lista_prefixo_Trie(Trie* tr, char* prefixo);
void libera_Trie(Trie* tr);

#endif