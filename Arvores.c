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

int inserirMusica(ARV_MUSICA **raiz,MUSICA *musica){
    ARV_MUSICA *novo=(ARV_MUSICA*)malloc(sizeof(ARV_MUSICA));
    if(novo == NULL){
        return 0;
    }
    strcpy(novo->musica.titulo, musica->titulo);
    novo->musica.quant_munitos=musica->quant_munitos;
    novo->direita=NULL;
    novo->esquerda=NULL;

    if(*raiz == NULL){
        *raiz=novo;
        return 1;
    }
    ARV_MUSICA *atual=*raiz;
    ARV_MUSICA *anterior=NULL;
    int valor = valorString(musica->titulo);
    while (atual){
        anterior = atual;
        int valor_atual = valorString(atual->musica.titulo);
        if(valor == valor_atual){
            free(novo);
            return -1;
        }
        if(valor > valor_atual)atual=atual->direita;
        else atual=atual->esquerda;
    } 
    if (valor >valorString(anterior->musica.titulo))anterior->direita=novo;
    else anterior->esquerda=novo;
    return 1;
}
int inserirAlbuns(ARV_ALBUNS **raiz,ALBUNS *albuns){

    ARV_ALBUNS *novo=(ARV_ALBUNS*)malloc(sizeof(ARV_ALBUNS));
    
    if(novo == NULL){
        return 0;
    }

    strcpy(novo->albuns.titulo,albuns->titulo);
    novo->albuns.ano_lancamento = albuns->ano_lancamento;
    novo->albuns.quant_musica = albuns->quant_musica;
    novo->albuns.musicas = NULL;

    novo->direita=NULL;
    novo->esquerda=NULL;  

    if(*raiz == NULL){
        *raiz = novo;
        return 1;
    }
    
    ARV_ALBUNS *atual= *raiz;
    ARV_ALBUNS *anterior = NULL;
    int valor = valorString(albuns->titulo);

    while(atual){
        anterior = atual;
        int valor_atual=valorString(atual->albuns.titulo);
        if (valor == valor_atual){
            free(novo);
            return -1;
        }
        if(valor > valor_atual)atual=atual->direita;
        else atual=atual->esquerda;   
    }
    if(valor > valorString(anterior->albuns.titulo))anterior->direita=novo;
    else anterior->esquerda = novo;
    return 1;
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

ARV_ALBUNS* buscarAlbum(ARV_ALBUNS *raiz,char *string){
    if(raiz == NULL){
        return NULL;
    }else if(valorString(raiz->albuns.titulo) == valorString(string)){
        return raiz;
    }
    if(valorString(raiz->albuns.titulo) < valorString(string)){
        return buscarAlbum(raiz->direita,string);
    }else{
        return buscarAlbum(raiz->esquerda,string);
    }
}
ARV_ARTISTA* buscarArtista(ARV_ARTISTA *raiz,char *string){
    if (raiz == NULL){
        return NULL; 
    }else if(valorString(raiz->artista.nome) == valorString(string)){
        return raiz;
    }if(valorString(raiz->artista.nome) < valorString(string)){
        return buscarArtista(raiz->direita,string);
    }else{
        return buscarArtista(raiz->esquerda,string);
    }
}

void imprimirMusica(ARV_MUSICA *raiz){
    if(raiz == NULL){
        return;
    }else{
        imprimirMusica(raiz->direita);
        printf("Tilulo da Musica: %s     Minutos: %.2f\n",raiz->musica.titulo,raiz->musica.quant_munitos); 
        imprimirMusica(raiz->esquerda);
    }
}
void imprimirAlbuns(ARV_ALBUNS *raiz){
    if (raiz == NULL){
        return;
    }else{
        imprimirAlbuns(raiz->direita);
        printf("Titulo do Album: %s     Ano de Lancamento: %d     Quantidade de Musica: %d\n",raiz->albuns.titulo,raiz->albuns.ano_lancamento,raiz->albuns.quant_musica);
        imprimirAlbuns(raiz->esquerda);
        
    }
}
void imprimirArtista(ARV_ARTISTA *raiz){

    if(raiz == NULL){
        return;
    }else{
        imprimirArtista(raiz->direita);
        printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",raiz->artista.nome,raiz->artista.tipo,raiz->artista.estilo,raiz->artista.quant_albuns);
        imprimirArtista(raiz->esquerda);
    }
}


