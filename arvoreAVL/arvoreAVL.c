#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvoreAVL.h"

int verificaInsersao(MUSICAPL *noAtual,MUSICAPL *musicapl){
    int compara = strcmp(noAtual->artista,musicapl->artista);
    if(compara != 0)return compara;
    compara = strcmp(noAtual->album,musicapl->album);
    if(compara != 0)return compara;
    return strcmp(noAtual->musica,musicapl->musica);   
}
ARV_ALBUNS* buscarAlbum(ARV_ALBUNS *raiz,char *titulo){
    ARV_ALBUNS *encontrou = NULL;
    if (raiz != NULL) {
        int compara = strcmp(raiz->albuns->titulo,titulo);
        if (compara == 0) {
            encontrou = raiz;  
        } else if (compara < 0) {
            encontrou = buscarAlbum(raiz->esquerda,titulo);
        } else {
            encontrou = buscarAlbum(raiz->esquerda,titulo);
        }
    }
    return encontrou;  
}
ARV_ARTISTA* buscarArtista(ARV_ARTISTA *raiz,char *nome){
    ARV_ARTISTA *encontrou = NULL;
    if (raiz != NULL) {
        int compara = strcmp(raiz->artista->nome,nome);
        if (compara == 0) {
            encontrou = raiz;  
        } else if (compara < 0) {
            encontrou = buscarArtista(raiz->esquerda,nome);
        } else {
            encontrou = buscarArtista(raiz->direita,nome);
        }
    }
    return encontrou;  
}
ARV_MUSICA* buscarMusica(ARV_MUSICA *raiz,char *titulo){
    ARV_MUSICA *encontrou = NULL;
    if (raiz != NULL) {
        int compara = strcmp(raiz->musica->titulo,titulo);
        if (compara == 0) {
            encontrou = raiz;  
        } else if (compara < 0) {
            encontrou = buscarMusica(raiz->esquerda,titulo);
        } else {
            encontrou = buscarMusica(raiz->direita,titulo);
        }
    }
    return encontrou;  
}

ARV_PLAYLIST* buscarPlayList(ARV_PLAYLIST *raiz,char *titulo){
    ARV_PLAYLIST *encontrou = NULL;
    if (raiz != NULL) {
        int compara = strcmp(raiz->playlist->titulo,titulo);
        if (compara == 0) {
            encontrou = raiz;  
        } else if (compara < 0) {
            encontrou = buscarPlayList(raiz->esquerda,titulo);
        } else {
            encontrou = buscarPlayList(raiz->direita,titulo);
        }
    }
    return encontrou;  
}

ARV_MUSICAPL* buscarMusicaPL(ARV_MUSICAPL*raiz,MUSICAPL *musicaPL){
    ARV_MUSICAPL *encontrou = NULL;
    if (raiz != NULL) {
        int compara = verificaInsersao(raiz->musicapl,musicaPL);
        if (compara == 0) {
            encontrou = raiz;  
        } else if (compara < 0) {
            encontrou = buscarMusicaPL(raiz->esquerda,musicaPL);
        } else {
            encontrou = buscarMusicaPL(raiz->direita,musicaPL);
        }
    }
    return encontrou;  
}

void printAlbum(ALBUNS *album){
    printf("Titulo do Album: %s     Ano de Lancamento: %d     Quantidade de Musica: %d\n",album->titulo,album->ano_lancamento,album->quant_musica);
        
}
void printMusica(MUSICA *musica){
    printf("Tilulo da Musica: %s     Minutos: %.2f\n",musica->titulo,musica->quant_munitos); 
        
}
void printArtista(ARTISTA *artista){
    printf("Nome do Artista: %s     Tipo: %s     Estilo Musical: %s    Quantidade de Albuns: %d\n",artista->nome,artista->tipo,artista->estilo,artista->quant_albuns);  
}

// I - Cadastrar Artista: cadastrar os dados dos artistas organizados em uma árvore binária pelo nome do
// artista a qualquer momento, o usuário pode cadastrar um artista a qualquer momento, não permita
// cadastro repetido. 

ARV_ARTISTA* novoArtista(ARTISTA *artista){
    ARV_ARTISTA *novo = (ARV_ARTISTA*)malloc(sizeof(ARV_ARTISTA));
    novo->artista = artista;
    novo->direita = NULL;
    novo->esquerda = NULL;
    return novo;
}
int inserirArtista(ARV_ARTISTA **raiz,ARTISTA *artista){
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz = novoArtista(artista);
    }else if (strcmp(artista->nome,(*raiz)->artista->nome) < 0){
        inserio = inserirArtista(&(*raiz)->esquerda, artista);
    }else if(strcmp(artista->nome,(*raiz)->artista->nome) > 0){
        inserio = inserirArtista(&(*raiz)->direita, artista);
    }else{
        inserio = 0;
    }
    return inserio;
}

// II - Cadastrar Álbuns: cadastrar os dados de Álbuns de um determinado artista organizados em uma árvore
// binária pelo título do álbum a qualquer momento, lembre-se um álbum só pode ser cadastrado para um
// artista já castrado e o álbum não pode se repetir para um mesmo artista. 

int inserirAlbuns(ARV_ALBUNS **raiz,ALBUNS *albuns){
    int inserio = 1;
    if (*raiz == NULL) {
        ARV_ALBUNS *novo = (ARV_ALBUNS*)malloc(sizeof(ARV_ALBUNS));
        novo->albuns = albuns;
        novo->direita = NULL;
        novo->esquerda = NULL;
        *raiz = novo;
    }else if (strcmp((*raiz)->albuns->titulo,albuns->titulo) < 0){
        inserio = inserirAlbuns(&(*raiz)->esquerda, albuns);
    }else if(strcmp((*raiz)->albuns->titulo,albuns->titulo) > 0){
        inserio = inserirAlbuns(&(*raiz)->direita, albuns);
    }else{
        inserio = 0;
    }
    return inserio;
}

// III - Cadastrar Músicas: cadastrar as músicas de um álbum de um artista em uma árvore binária organizada
// pelo título, lembre-se uma música só pode ser cadastrada para um álbum que já existe e a música não
// pode se repetir para um mesmo álbum. 
int inserirMusica(ARV_MUSICA **raiz,MUSICA *musica){
    int inserio = 1;
    if (*raiz == NULL) {
        ARV_MUSICA *novo = (ARV_MUSICA*)malloc(sizeof(ARV_MUSICA));
        novo->musica = musica;
        novo->direita = NULL;
        novo->esquerda = NULL;
        *raiz = novo;
    }else if (strcmp((*raiz)->musica->titulo,musica->titulo) < 0){
        inserio = inserirMusica(&(*raiz)->esquerda, musica);
    }else if(strcmp((*raiz)->musica->titulo,musica->titulo) > 0){
        inserio = inserirMusica(&(*raiz)->direita, musica);
    }else{
        inserio = 0;
    }
    return inserio;
}

//IV - Mostrar todos os artistas cadastrados. 
void imprimirArtista(ARV_ARTISTA *raiz){
    if(raiz != NULL){
        printArtista(raiz->artista);
        imprimirArtista(raiz->direita);
        imprimirArtista(raiz->esquerda);
    }
}

//V - Mostrar todos os artistas cadastrados de um determinado tipo. 
void impArtistaTipo(ARV_ARTISTA *raiz,char *tipo){
    if(raiz != NULL){ 
        if(strcmp(raiz->artista->tipo,tipo)==0){
            printArtista(raiz->artista);
        }
        impArtistaTipo(raiz->direita,tipo);
        impArtistaTipo(raiz->esquerda,tipo);
    }
}

// VI - Mostrar todos os artistas cadastrados de um determinado estilo musical. 
void impArtistaEstilo(ARV_ARTISTA *raiz,char *estilo){
    if (raiz != NULL){
        if (strcmp(raiz->artista->estilo,estilo)==0){
            printArtista(raiz->artista);
        } 
        impArtistaEstilo(raiz->direita,estilo);
        impArtistaEstilo(raiz->esquerda,estilo); 
    } 
}

// VII - Mostrar todos os artistas cadastrados de um determinado estilo musical e tipo de artista. 
void impArtistaTipoEstilo(ARV_ARTISTA *raiz,char *tipo,char *estilo){
    if (raiz != NULL){
        if (strcmp(raiz->artista->tipo,tipo)==0 && strcmp(raiz->artista->estilo,estilo)==0){
            printArtista(raiz->artista);
        }
        impArtistaTipoEstilo(raiz->direita,tipo,estilo);
        impArtistaTipoEstilo(raiz->esquerda,tipo,estilo);
    }
}

// VIII - Mostrar todos os álbuns de um determinado artista.
void imprimirAlbuns(ARV_ALBUNS *raiz){
    if (raiz != NULL){
        imprimirAlbuns(raiz->direita);
        printAlbum(raiz->albuns);
        imprimirAlbuns(raiz->esquerda);   
    }
}

// IX Nao testada
void impAlbumAno(ARV_ALBUNS *raiz,int *ano){
    if (raiz != NULL){
        if(raiz->albuns->ano_lancamento == *ano){
            printAlbum(raiz->albuns);
        }
        impAlbumAno(raiz->direita,ano);
        impAlbumAno(raiz->esquerda,ano);
    }
}

// X - Mostrar todas as músicas de um determinado álbum de um determinado artista. 
void imprimirMusica(ARV_MUSICA *raiz){
    if(raiz != NULL){
        printMusica(raiz->musica);
        imprimirMusica(raiz->direita);
        imprimirMusica(raiz->esquerda);
    }
}

// XI - Mostrar todos os álbuns de um determinado ano de todos os artistas cadastrados.
void todosAlbumAno(ARV_ALBUNS *raiz,int *ano){
    if (raiz != NULL){
        if (raiz->albuns->ano_lancamento == *ano){
           printAlbum(raiz->albuns);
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
// XII


// XIII - )Criar uma árvore binária de playlists, na qual cada playlist contém um nome (organização da árvore), e
// uma árvore binária de músicas. Não permita playlist com títulos iguais. As músicas das playlists devem
// estar cadastradas na árvore de músicas de um álbum de um artista. A árvore de música da playlist deve
// conter: nome do artista, título do álbum e o título da Música

int inserirPlayList(ARV_PLAYLIST **raiz,PLAYLIST *playlist){ 
    int inserio = 1;
    if (*raiz == NULL) {
        ARV_PLAYLIST *novo = (ARV_PLAYLIST*)malloc(sizeof(ARV_PLAYLIST));
        novo->playlist = playlist;
        novo->direita = NULL;
        novo->esquerda = NULL;
        *raiz = novo;
    }else if (strcmp((*raiz)->playlist->titulo,playlist->titulo) < 0){
        inserio = inserirPlayList(&(*raiz)->esquerda,playlist);
    }else if(strcmp((*raiz)->playlist->titulo,playlist->titulo) > 0){
        inserio = inserirPlayList(&(*raiz)->direita, playlist);
    }else{
        inserio = 0;
    }
    return inserio;
}
int inserirMusicaPL(ARV_MUSICAPL **raiz,MUSICAPL *musicapl){
    int inserio = 1; 
    if (*raiz == NULL) {
        ARV_MUSICAPL *novo = (ARV_MUSICAPL*)malloc(sizeof(ARV_MUSICAPL));
        novo->musicapl = musicapl;
        novo->direita = NULL;
        novo->esquerda = NULL;
        *raiz = novo;
    }else if (verificaInsersao((*raiz)->musicapl,musicapl) < 0){
        inserio = inserirMusicaPL(&(*raiz)->esquerda,musicapl);
    }else if(verificaInsersao((*raiz)->musicapl,musicapl) > 0){
        inserio = inserirMusicaPL(&(*raiz)->direita,musicapl);
    }else{
        inserio = -1;
    }
    return inserio;
}
void inserirMusicaPlayList(ARV_ARTISTA *arv_artista,ARV_PLAYLIST *playlista,char *artista,char *album,char *musica){
    ARV_ARTISTA *buscar_artista=buscarArtista(arv_artista,artista);
    if (buscar_artista){
        ARV_ALBUNS *buscar_album=buscarAlbum(buscar_artista->artista->albuns,album);
        if (buscar_album){
            ARV_MUSICA *buscar_musica=buscarMusica(buscar_album->albuns->musicas,musica);
            if (buscar_musica){
                MUSICAPL *musicaPL=(MUSICAPL*)malloc(sizeof(MUSICAPL));
                strcpy(musicaPL->artista,buscar_artista->artista->nome);
                strcpy(musicaPL->album,buscar_album->albuns->titulo);
                strcpy(musicaPL->musica,buscar_musica->musica->titulo);
                int retorno=inserirMusicaPL(&playlista->playlist->musicaPL,musicaPL);
                if (retorno){
                    printf("Musica %s inserida na playlist %s com sucesso!",musica,playlista->playlist->titulo);
                }else{
                    printf("Ja existe na Playlit");
                } 
            }else{
                printf("Musica nao encontrado");
            } 
        }else{
            printf("Album nao encontrado");
        }
    }else{
        printf("Artista nao encontrado");
    } 
}
// XIV - Mostrar todos os dados de uma determinada playlist. 
void imprimirMuscPlayList(ARV_MUSICAPL *raiz){
    if (raiz != NULL){
        printf("Artista: %s     Album: %s     Musica: %s\n",raiz->musicapl->artista,raiz->musicapl->album,raiz->musicapl->musica);
        imprimirMuscPlayList(raiz->esquerda);
        imprimirMuscPlayList(raiz->direita);
        
    }
}
void imprimirPlayList(ARV_PLAYLIST *raiz){
    if (raiz != NULL){
        printf("\nPlayLista: %s\n",raiz->playlist->titulo);
        imprimirMuscPlayList(raiz->playlist->musicaPL);  
        imprimirPlayList(raiz->esquerda);
        imprimirPlayList(raiz->direita);
    }
}

// XV - Permita remover uma música de uma determinada playlist. 
int removerMusicaPL(ARV_MUSICAPL **raiz,MUSICAPL *musicaPL){
    int removeu=1;
    if (*raiz != NULL) {
        int compara = verificaInsersao((*raiz)->musicapl,musicaPL);  
        if(compara == 0){
            ARV_MUSICAPL *aux;
            if ((*raiz)->direita == NULL && (*raiz)->esquerda == NULL){ 
                aux=*raiz;
                *raiz = NULL;
                free(aux);
            }else if ((*raiz)->direita != NULL && (*raiz)->esquerda != NULL){ 
                ARV_MUSICAPL *menor = (*raiz)->direita;
                while (menor->esquerda) menor = menor->esquerda;
                (*raiz)->musicapl = menor->musicapl;
                removeu = removerMusicaPL(&(*raiz)->direita,menor->musicapl);
            } else {
                ARV_MUSICAPL *folha;
                if ((*raiz)->esquerda != NULL) folha = (*raiz)->esquerda;
                else folha = (*raiz)->direita;
                aux=*raiz;
                *raiz=folha;
                free(aux);
            }
        }else{
            if (compara < 0) {
                removeu = removerMusicaPL(&(*raiz)->esquerda,musicaPL);
            }else{
                removeu = removerMusicaPL(&(*raiz)->direita, musicaPL);
            }
        }
    }else{
        removeu = 0;
    }
    return removeu;
}

// XVI - Permita remover uma playlist, lembre-se de remover a árvore binária da playlist também. 
void freeArvMusicaPL(ARV_MUSICAPL **raiz){
    if(*raiz != NULL){
        freeArvMusicaPL(&(*raiz)->esquerda);
        freeArvMusicaPL(&(*raiz)->direita);
        if ((*raiz)->musicapl != NULL){
            free((*raiz)->musicapl);
        }
        free(*raiz);
        *raiz =NULL;
    }
} 
int removerPlayList(ARV_PLAYLIST **raiz, char *titulo) {
    int removeu=1;
    if (*raiz != NULL) {
        int compara = strcmp((*raiz)->playlist->titulo,titulo);  
        if(compara == 0){
            freeArvMusicaPL(&(*raiz)->playlist->musicaPL);
            ARV_PLAYLIST *aux;
            if ((*raiz)->direita == NULL && (*raiz)->esquerda == NULL){ 
                aux=*raiz;
                *raiz = NULL;
                free(aux);
            }else if ((*raiz)->direita != NULL && (*raiz)->esquerda != NULL){ 
                ARV_PLAYLIST *menor = (*raiz)->direita;
                while (menor->esquerda) menor = menor->esquerda;
                (*raiz)->playlist = menor->playlist;
                removeu = removerPlayList(&(*raiz)->direita,menor->playlist->titulo);
            } else {
                ARV_PLAYLIST *folha;
                if ((*raiz)->esquerda != NULL) folha = (*raiz)->esquerda;
                else folha = (*raiz)->direita;
                aux=*raiz;
                *raiz=folha;
                free(aux);
            }
        }else{
            if (compara < 0) {
                removeu = removerPlayList(&(*raiz)->esquerda,titulo);
            }else{
                removeu = removerPlayList(&(*raiz)->direita, titulo);
            }
        }
    }else{
        removeu = 0;
    }
    return removeu;
}

// XVIII - Permita remover uma música de um determinado álbum de um determinado artista. Lembre-se só
// poderá ser removida se não fizer parte de nenhuma playlist. 

int removerMusica(ARV_MUSICA **raiz,char *titulo) {
    int removeu=1;
    if (*raiz != NULL) {
        int compara = strcmp((*raiz)->musica->titulo,titulo);  
        if(compara == 0){
            ARV_MUSICA *aux;
            if ((*raiz)->direita == NULL && (*raiz)->esquerda == NULL){ 
                aux=*raiz;
                *raiz = NULL;
                free(aux);
            }else if ((*raiz)->direita != NULL && (*raiz)->esquerda != NULL){ 
                ARV_MUSICA *menor = (*raiz)->direita;
                while (menor->esquerda) menor = menor->esquerda;
                (*raiz)->musica = menor->musica;
                removeu = removerMusica(&(*raiz)->direita,menor->musica->titulo);
            } else {
                ARV_MUSICA *folha;
                if ((*raiz)->esquerda != NULL) folha = (*raiz)->esquerda;
                else folha = (*raiz)->direita;
                aux=*raiz;
                *raiz=folha;
                free(aux);
            }
        }else{
            if (compara < 0) {
                removeu = removerMusica(&(*raiz)->esquerda,titulo);
            }else{
                removeu = removerMusica(&(*raiz)->direita, titulo);
            }
        }
    }else{
        removeu = 0;
    }
    return removeu;
}

int verificaMuscaPlayList(ARV_PLAYLIST *raiz,MUSICAPL *musicaPL){
    int encontro = 1;
    if (raiz != NULL){
        ARV_MUSICAPL *buscar_musicaPl= buscarMusicaPL(raiz->playlist->musicaPL,musicaPL);
        if (buscar_musicaPl){
            encontro = 0;
        }else{
            encontro = verificaMuscaPlayList(raiz->esquerda,musicaPL);
            encontro = verificaMuscaPlayList(raiz->direita,musicaPL);
        }
    }
    return encontro;  
}

void encontraRemoveMusica(ARV_ARTISTA *avr_artista,ARV_PLAYLIST *arv_playlist,MUSICAPL *musicaPl){
    if(verificaMuscaPlayList(arv_playlist,musicaPl)){
        ARV_ARTISTA *buscar_artista = buscarArtista(avr_artista,musicaPl->artista);
        if (buscar_artista){
            ARV_ALBUNS *buscar_album = buscarAlbum(buscar_artista->artista->albuns,musicaPl->album);
            if (buscar_album){
                int retorno = removerMusica(&buscar_album->albuns->musicas,musicaPl->musica);
                if (retorno){
                    buscar_album->albuns->quant_musica-=1;
                    printf("\n\nMusica %s removida com sucesso!",musicaPl->musica);
                }else{
                    printf("Musica %s nao existe",musicaPl->musica);
                }
            }else{
                printf("\n\nMusica %s nao pertence ao album %s",musicaPl->musica,musicaPl->album);
            }
        }else{
            printf("\n\nMusica %s nao pertence ao artista %s",musicaPl->musica,musicaPl->artista);
        }
    }else{
        printf("n\nMusica %s esta na playlist nao pode ser removida",musicaPl->musica);
    }
} 






