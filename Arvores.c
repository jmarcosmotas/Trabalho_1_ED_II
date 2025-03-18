#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvores.h"

int valorString(char *string){
    int tamanho = strlen(string);
    int i,valor=0;
    for (i = 0; i < tamanho; i++){
        valor+=string[i];
    }
    return valor;
}
int inserirArtista(ARV_ARTISTA **raiz,ARTISTA *artista){

    ARV_ARTISTA *novo = (ARV_ARTISTA*)malloc(sizeof(ARV_ARTISTA));

    if(novo == NULL)return 0;

    strcpy(novo->artista.nome, artista->nome);
    strcpy(novo->artista.tipo, artista->tipo);
    strcpy(novo->artista.estilo,artista->estilo);
    novo->artista.quant_albuns = artista->quant_albuns;
    novo->artista.albuns=NULL;

    novo->direita=NULL;
    novo->esquerda=NULL;

    if(*raiz == NULL){
        *raiz = novo;
        return 1;
    }

    ARV_ARTISTA *atual = *raiz;
    ARV_ARTISTA *anterior = NULL;

    int valor = valorString(artista->nome);

    while (atual){
        anterior=atual;
        int valor_atual=valorString(atual->artista.nome);
        if(valor_atual == valor){
            free(novo);
            return -1;
        }
        if(valor > valor_atual)atual = atual->direita;
        else atual = atual->esquerda;
    }

    if(valor > valorString(anterior->artista.nome))anterior->direita=novo;
    else anterior->esquerda = novo;

    return 1;
}
void imprimirArtista(ARV_ARTISTA *raiz){
    if(raiz == NULL){
        return;
    }else{
        imprimirArtista(raiz->direita);
        imprimirArtista(raiz->esquerda);
        printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",raiz->artista.nome,raiz->artista.tipo,raiz->artista.estilo,raiz->artista.quant_albuns);
    }
}