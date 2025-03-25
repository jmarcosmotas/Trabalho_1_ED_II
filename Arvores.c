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

// I - Cadastrar Artista: cadastrar os dados dos artistas organizados em uma árvore binária pelo nome do
// artista a qualquer momento, o usuário pode cadastrar um artista a qualquer momento, não permita
// cadastro repetido. 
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

// II - Cadastrar Álbuns: cadastrar os dados de Álbuns de um determinado artista organizados em uma árvore
// binária pelo título do álbum a qualquer momento, lembre-se um álbum só pode ser cadastrado para um
// artista já castrado e o álbum não pode se repetir para um mesmo artista. 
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
// III - Cadastrar Músicas: cadastrar as músicas de um álbum de um artista em uma árvore binária organizada
// pelo título, lembre-se uma música só pode ser cadastrada para um álbum que já existe e a música não
// pode se repetir para um mesmo álbum. 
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
//IV - Mostrar todos os artistas cadastrados. 
void imprimirArtista(ARV_ARTISTA *raiz){
    if(raiz != NULL){
        printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",raiz->artista->nome,raiz->artista->tipo,raiz->artista->estilo,raiz->artista->quant_albuns);
        imprimirArtista(raiz->direita);
        imprimirArtista(raiz->esquerda);
    }
}
//V - Mostrar todos os artistas cadastrados de um determinado tipo. 
void impArtistaTipo(ARV_ARTISTA *raiz,char *tipo){
    if(raiz != NULL){ 
        if(strcmp(raiz->artista->tipo,tipo)==0){
            printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",raiz->artista->nome,raiz->artista->tipo,raiz->artista->estilo,raiz->artista->quant_albuns);
        }
        impArtistaTipo(raiz->direita,tipo);
        impArtistaTipo(raiz->esquerda,tipo);
    }
}
// VI - Mostrar todos os artistas cadastrados de um determinado estilo musical. 
void impArtistaEstilo(ARV_ARTISTA *raiz,char *estilo){
    if (raiz != NULL){
        if (strcmp(raiz->artista->estilo,estilo)==0){
            printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",raiz->artista->nome,raiz->artista->tipo,raiz->artista->estilo,raiz->artista->quant_albuns);
        } 
        impArtistaEstilo(raiz->direita,estilo);
        impArtistaEstilo(raiz->esquerda,estilo); 
    } 
}
// VII - Mostrar todos os artistas cadastrados de um determinado estilo musical e tipo de artista. 
void impArtistaTipoEstilo(ARV_ARTISTA *raiz,char *tipo,char *estilo){
    if (raiz != NULL){
        if (strcmp(raiz->artista->tipo,tipo)==0 && strcmp(raiz->artista->estilo,estilo)==0){
            printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",raiz->artista->nome,raiz->artista->tipo,raiz->artista->estilo,raiz->artista->quant_albuns);
        }
        impArtistaTipoEstilo(raiz->direita,tipo,estilo);
        impArtistaTipoEstilo(raiz->esquerda,tipo,estilo);
    }
}
// VIII - Mostrar todos os álbuns de um determinado artista.
void imprimirAlbuns(ARV_ALBUNS *raiz){
    if (raiz != NULL){
        imprimirAlbuns(raiz->direita);
        printf("Titulo do Album: %s     Ano de Lancamento: %d     Quantidade de Musica: %d\n",raiz->albuns->titulo,raiz->albuns->ano_lancamento,raiz->albuns->quant_musica);
        imprimirAlbuns(raiz->esquerda);   
    }
}
// IX

// X - Mostrar todas as músicas de um determinado álbum de um determinado artista. 
void imprimirMusica(ARV_MUSICA *raiz){
    if(raiz != NULL){
        imprimirMusica(raiz->direita);
        printf("Tilulo da Musica: %s     Minutos: %.2f\n",raiz->musica->titulo,raiz->musica->quant_munitos); 
        imprimirMusica(raiz->esquerda);
    }
}

// XI - Mostrar todos os álbuns de um determinado ano de todos os artistas cadastrados.
void todosAlbumAno(ARV_ALBUNS *raiz,int *ano){
    if (raiz != NULL){
        if (raiz->albuns->ano_lancamento == *ano){
            printf("Titulo do Album: %s     Ano de Lancamento: %d     Quantidade de Musica: %d\n",raiz->albuns->titulo,raiz->albuns->ano_lancamento,raiz->albuns->quant_musica);
        }
        todosAlbumAno(raiz->direita,ano);
        todosAlbumAno(raiz->esquerda,ano);
    }
}
void impAlbumAnoTodos(ARV_ARTISTA *raiz,int *ano){
    if(raiz != NULL){
        if(raiz->artista->albuns != NULL){
            todosAlbumAno(raiz->artista->albuns,ano);
        }
        impAlbumAnoTodos(raiz->direita,ano);
        impAlbumAnoTodos(raiz->esquerda,ano);
    }
}

