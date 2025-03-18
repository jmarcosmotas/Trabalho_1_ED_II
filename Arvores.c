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
    if(valor > valorString(albuns->titulo))anterior->direita=novo;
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

ARV_ARTISTA* buscaArtista(ARV_ARTISTA *raiz,char *nome){
    if (raiz == NULL){
        return NULL; 
    }else if(valorString(raiz->artista.nome) == valorString(nome)){
        return raiz;
    }if(valorString(raiz->artista.nome) < valorString(nome)){
        return buscaArtista(raiz->direita,nome);
    }else{
        return buscaArtista(raiz->esquerda,nome);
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
        imprimirArtista(raiz->esquerda);
        printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",raiz->artista.nome,raiz->artista.tipo,raiz->artista.estilo,raiz->artista.quant_albuns);
    }
}

// // Função para inserir um álbum na árvore de álbuns de um artista
// int inserirAlbumNaArvoreDeArtista(ARV_ARTISTA **raiz_artista, char *nome_artista, ALBUNS *album) {
//     ARV_ARTISTA *artista = buscaArtista(*raiz_artista, nome_artista);

//     // Se o artista foi encontrado, insere o álbum na árvore de álbuns
//     if (artista != NULL) {
//         return inserirAlbuns(&artista->artista.albuns, album);
//     }

//     // Se o artista não for encontrado
//     return -1;
// }

// // Função auxiliar para inserir um álbum na árvore de álbuns (como já foi implementado antes)
// int inserirAlbuns(ARV_ALBUNS **raiz, ALBUNS *album) {
//     ARV_ALBUNS *novo = (ARV_ALBUNS*)malloc(sizeof(ARV_ALBUNS));
//     if (novo == NULL) return 0;

//     // Preenche os dados do álbum
//     strcpy(novo->albuns.titulo, album->titulo);
//     novo->albuns.ano_lancamento = album->ano_lancamento;
//     novo->albuns.quant_musica = album->quant_musica;
//     novo->albuns.musicas = album->musicas;  // Não altere a alocação das músicas, a lógica depende da implementação

//     novo->direita = NULL;
//     novo->esquerda = NULL;

//     if (*raiz == NULL) {
//         *raiz = novo;
//         return 1;
//     }

//     // Insere o álbum na árvore binária de álbuns
//     ARV_ALBUNS *atual = *raiz;
//     ARV_ALBUNS *anterior = NULL;
//     int valor = valorString(album->titulo);

//     while (atual != NULL) {
//         anterior = atual;
//         int valor_atual = valorString(atual->albuns.titulo);
//         if (valor == valor_atual) {
//             free(novo);
//             return -1;  // Álbum já existe
//         }
//         if (valor > valor_atual) atual = atual->direita;
//         else atual = atual->esquerda;
//     }

//     if (valor > valorString(anterior->albuns.titulo))
//         anterior->direita = novo;
//     else
//         anterior->esquerda = novo;

//     return 1;  // Álbum inserido com sucesso
// }
