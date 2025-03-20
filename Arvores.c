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

void inserirMusica(ARV_MUSICA **raiz,MUSICA *musica){
    ARV_MUSICA *novo=(ARV_MUSICA*)malloc(sizeof(ARV_MUSICA));
    novo->musica=musica;
    novo->direita=NULL;
    novo->esquerda=NULL;
    if(*raiz == NULL){
        *raiz = novo;
    }else{
        if (valorString(musica->titulo) == valorString((*raiz)->musica->titulo)){
            free(novo);
        }else{
            if (valorString(musica->titulo) > valorString((*raiz)->musica->titulo)) {
                inserirMusica(&(*raiz)->direita,musica);
            } else {
                inserirMusica(&(*raiz)->esquerda,musica);
            }
        }
    }
}
void inserirAlbuns(ARV_ALBUNS **raiz,ALBUNS *albuns){
    ARV_ALBUNS *novo=(ARV_ALBUNS*)malloc(sizeof(ARV_ALBUNS));
    novo->albuns=albuns;
    novo->direita=NULL;
    novo->esquerda=NULL;
    if(*raiz == NULL){
        *raiz = novo;
    }else{
        if (valorString(albuns->titulo) == valorString((*raiz)->albuns->titulo)){
            free(novo);
        }else{
            if (valorString(albuns->titulo) > valorString((*raiz)->albuns->titulo)) {
                inserirAlbuns(&(*raiz)->direita,albuns);
            } else {
                inserirAlbuns(&(*raiz)->esquerda,albuns);
            }
        }
    }
}
void inserirArtista(ARV_ARTISTA **raiz,ARTISTA *artista){

    ARV_ARTISTA *novo=(ARV_ARTISTA*)malloc(sizeof(ARV_ARTISTA));
    if(novo == NULL)return;

    novo->artista=artista;
    novo->direita=NULL;
    novo->esquerda=NULL;

    if(*raiz == NULL){
        *raiz = novo;
    }else{
        if (valorString(artista->nome) == valorString((*raiz)->artista->nome)){
            free(novo);
        }else{
            if (valorString(artista->nome) > valorString((*raiz)->artista->nome)) {
                inserirArtista(&(*raiz)->direita,artista);
            } else {
                inserirArtista(&(*raiz)->esquerda,artista);
            }
        }
    }
}

ARV_ALBUNS* buscarAlbum(ARV_ALBUNS *raiz,char *string){
    if(raiz == NULL){
        return NULL;
    }else if(valorString(raiz->albuns->titulo) == valorString(string)){
        return raiz;
    }
    if(valorString(raiz->albuns->titulo) < valorString(string)){
        return buscarAlbum(raiz->direita,string);
    }else{
        return buscarAlbum(raiz->esquerda,string);
    }
}
ARV_ARTISTA* buscarArtista(ARV_ARTISTA *raiz,char *string){
    if (raiz == NULL){
        return NULL; 
    }else if(valorString(raiz->artista->nome) == valorString(string)){
        return raiz;
    }if(valorString(raiz->artista->nome) < valorString(string)){
        return buscarArtista(raiz->direita,string);
    }else{
        return buscarArtista(raiz->esquerda,string);
    }
}

void imprimirMusica(ARV_MUSICA *raiz){
    if(raiz != NULL){
        imprimirMusica(raiz->direita);
        printf("Tilulo da Musica: %s     Minutos: %.2f\n",raiz->musica->titulo,raiz->musica->quant_munitos); 
        imprimirMusica(raiz->esquerda);
    }
}
void imprimirAlbuns(ARV_ALBUNS *raiz){
    if (raiz != NULL){
        imprimirAlbuns(raiz->direita);
        printf("Titulo do Album: %s     Ano de Lancamento: %d     Quantidade de Musica: %d\n",raiz->albuns->titulo,raiz->albuns->ano_lancamento,raiz->albuns->quant_musica);
        imprimirAlbuns(raiz->esquerda);   
    }
}
void imprimirArtista(ARV_ARTISTA *raiz){
    if(raiz != NULL){
        imprimirArtista(raiz->direita);
        printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",raiz->artista->nome,raiz->artista->tipo,raiz->artista->estilo,raiz->artista->quant_albuns);
        imprimirArtista(raiz->esquerda);
    }
}


