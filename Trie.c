#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Trie.h"

struct trie{
    struct trie *filhos[26];
    int end_flag;
};

Trie* cria_Trie(){
    Trie* tr = (struct trie*) calloc(1, sizeof(struct trie));
    if(tr == NULL) return NULL;
    return tr;
}

int insere_Trie(Trie* tr, char* str){
    if(tr == NULL) return 0;
    for(int i = 0; str[i] != '\0'; i++){
        if(tr->filhos[str[i] - 'a'] == NULL){
            tr->filhos[str[i] - 'a'] = cria_Trie(); //faz o filho que era NULL receber o novo no
            if(tr->filhos[str[i] - 'a'] == NULL) return 0;
        }
        tr = tr->filhos[str[i] - 'a']; //avança 
    }
    tr->end_flag = 1;
    return 1;
}

void monta_palavras(Trie *tr, char** buffer, int str_size, int* max){
    if (tr->end_flag == 1){
        (*buffer)[str_size] = '\0'; //finaliza a palavra
        printf("%s\n", *buffer);
    }
    for(int i = 0; i < 26; i++){
        if(tr->filhos[i] != NULL){
            if(str_size == *max){
                *max = (*max)*2;
                char* aux = realloc(*buffer, (*max)+1); //adapta o tamanho do buffer
                if(aux == NULL) return;
                *buffer = aux;
                (*buffer)[*max] = '\0';
            }
            (*buffer)[str_size] = 'a' + i; //calcula a letra pelo valor ascii 
            monta_palavras(tr->filhos[i],buffer,str_size+1,max);
        }
    }
    //funcionou. Agora é liberar o buffer, criar libera_Trie, refinar tudo, tentar deixar legivel, commitar, e criar a main 

}

void lista_prefixo_Trie(Trie* tr, char* prefixo){
    if(tr == NULL) return;
    int max = strlen(prefixo);
    if (max == 0) return; //convenção: se não passou prefixo então não sugere nenhum complemento
    int str_size = max; 
    char* buffer = malloc(max * sizeof(char) + 1);
    if (buffer == NULL) return;
    strcpy(buffer, prefixo); buffer[max] = '\0';
    for(int i = 0; prefixo[i] != '\0'; i++){
        tr = tr->filhos[prefixo[i] - 'a'];
        if(tr == NULL) return; //prefixo não contido na arvore, ent n lista nada
    }
    //percorre até o final de cada caminho(palavra) a partir do prefixo
    monta_palavras(tr, &buffer, str_size, &max);
    free(buffer);
}


void libera_Trie(Trie *tr){
    if (tr == NULL) return;
    for(int i=0; i<26; i++){
        if(tr->filhos[i] != NULL){
            libera_Trie(tr->filhos[i]);
        }
    }
    free(tr);
}

int main(void){
    Trie *tr = cria_Trie();
    insere_Trie(tr,"and");
    insere_Trie(tr,"ant");
    insere_Trie(tr,"damasco");
    insere_Trie(tr,"damasce");
    insere_Trie(tr,"damasca");
    lista_prefixo_Trie(tr,"d");
    libera_Trie(tr);
    return 0;
}