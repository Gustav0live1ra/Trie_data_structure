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
        Trie* f = tr->filhos[str[i] - 'a']; //ponteiro para o filho
        if(f == NULL){
            tr->filhos[str[i] - 'a'] = cria_Trie(); //faz o filho que era NULL receber o novo no
            if(tr->filhos[str[i] - 'a'] == NULL) return 0;
        }
        tr = f; //avança 
    }
    tr->end_flag = 1;
    return 1;
}

char* monta_palavras(Trie *tr, char* buffer, int str_size, int max, char* const alf){
    if (tr->end_flag == 1){
        printf("%s\n", buffer);
        buffer[str_size-1] = '\0';  //retorna removendo oq preencheu do buffer
        return buffer;
    }
    for(int i = 0; i < 26; i++){
        if(tr->filhos[i] != NULL){
            if(str_size == max){
                max = max*2;
                buffer = realloc(buffer, max+1); //adapta o tamanho do buffer
                if(buffer == NULL) return NULL;
                buffer[max] = '\0';
            }
            buffer[str_size] = alf[i];
            str_size++;
            buffer = monta_palavras(tr->filhos[i],buffer,str_size,max,alf);
            str_size--;
        }
    }
    buffer[str_size-1] = '\0';
    return buffer;
        
}

void lista_prefixo_Trie(Trie* tr, char* prefixo){
    if(tr == NULL) return;
    int max = strlen(prefixo);
    int str_size = max; 
    char* buffer = malloc(max * sizeof(char) + 1);
    strcpy(buffer, prefixo); buffer[max] = '\0';
    for(int i = 0; prefixo[i] != '\0'; i++){
        tr = tr->filhos[prefixo[i] - 'a'];
        if(tr == NULL) return; //prefixo não contido na arvore, ent n lista nada
    }
    char* alfabeto = "abcdefghijklmnopqrstuvwxyz";
    //percorre até o final de cada caminho(palavra) a partir do prefixo
    if(monta_palavras(tr, buffer, str_size, max, alfabeto) == NULL) printf("\nESTOURO DE MEMORIA\n");
}

int main(void){
    Trie *tr = cria_Trie();
    insere_Trie(tr,"and");
    insere_Trie(tr,"ant");
    insere_Trie(tr,"dad");
    insere_Trie(tr,"do");
    lista_prefixo_Trie(tr,"an");
    return 0;
}