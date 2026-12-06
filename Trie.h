#ifndef TRIE_H
#define TRIE_H

typedef struct trie Trie;

Trie* cria_Trie(); //cria a arvore Trie
int insere_Trie(Trie* tr, const char* str);
int lista_prefixo_Trie(Trie* tr, const char* prefixo);
int palavra_valida(const char* str);
void libera_Trie(Trie* tr);

#endif