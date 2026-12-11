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
    return tr; //se for NULL retorna NULL
}

int insere_Trie(Trie* tr, const char* str){
    if(tr == NULL) return 0;
    if(str[0] == '\0') return 0; //str vazia não entra
    for(int i = 0; str[i] != '\0'; i++){
        if(tr->filhos[str[i] - 'a'] == NULL){ //localiza o ponteiro que representa a letra
            tr->filhos[str[i] - 'a'] = cria_Trie(); //faz o filho que era NULL receber o novo no
            if(tr->filhos[str[i] - 'a'] == NULL) return 0;
        }
        tr = tr->filhos[str[i] - 'a']; //avança 
    }
    tr->end_flag = 1;
    return 1;
}

static void monta_palavras(Trie *tr, char** buffer, int str_size, int* max){
    if (tr->end_flag == 1){
        (*buffer)[str_size] = '\0'; //finaliza a palavra
        printf("    %s\n", *buffer);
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
            (*buffer)[str_size] = 'a' + i; //calcula a letra pelo pos do ponteiro 
            monta_palavras(tr->filhos[i],buffer,str_size+1,max);
        }
    }

}

int palavra_valida(const char* str){
    for(int i=0; str[i]!='\0';i++){
        if(str[i] < 'a' || str[i] > 'z'){ //se não estiver entre o alfabeto minusculo
            return 0;
        }
    }
    return 1;
}

int lista_prefixo_Trie(Trie* tr, const char* prefixo){
    if(tr == NULL) return 0;
    int str_size = strlen(prefixo); 
    int max = str_size>0 ? str_size : 16; //tamanho max do buffer
    char* buffer = malloc(max * sizeof(char) + 1);
    if (buffer == NULL) return 0;
    strcpy(buffer, prefixo); buffer[max] = '\0';
    for(int i = 0; prefixo[i] != '\0'; i++){
        tr = tr->filhos[prefixo[i] - 'a'];
        if(tr == NULL){ //prefixo não contido na arvore, ent n lista nada
            free(buffer);
            return 0;
        }; 
    }
    //percorre até o final de cada caminho(palavra) a partir do prefixo
    monta_palavras(tr, &buffer, str_size, &max);
    free(buffer);
    return 1;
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

