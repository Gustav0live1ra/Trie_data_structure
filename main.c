#include <stdio.h>
#include <ctype.h>
#include "Trie.h"

int main(void){
    Trie *tr = cria_Trie();
    int qnt_palavras=0;
    char str[256]; //limite maximo de entrada
    scanf("%d",&qnt_palavras);
    while(qnt_palavras--){
        scanf("%255s", str);
        for (int i = 0; str[i] != '\0'; i++){
            if(str[i] >= 'A' && str[i] <= 'Z')
                str[i] = tolower((unsigned char)str[i]); //converte as letras maiusculas para minusculas
        }
        int valida = palavra_valida(str);
        if(!valida){
            printf("palavra invalida: %s\n", str);
            continue;
        }
        insere_Trie(tr, str);
    }    

    int qnt_prefixos;
    scanf("%d", &qnt_prefixos);
    while(qnt_prefixos--){
        scanf("%255s", str);
        if(str[0] == '*'  && str[1] == '\0')
            str[0] = '\0';
        else if(!palavra_valida(str)){
            printf("prefixo invalido: %s\n", str);
            continue;
        }
        printf("-Prefixo '%s':\n", str);
        if(!lista_prefixo_Trie(tr,str)){
            printf("    Nenhuma palavra encontrada\n");
        }
    }
    libera_Trie(tr);
    return 0;
}