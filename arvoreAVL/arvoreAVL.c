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
        int compara = strcmp(titulo,raiz->albuns->titulo);
        if (compara == 0) {
            encontrou = raiz;  
        } else if (compara < 0) {
            encontrou = buscarAlbum(raiz->esquerda,titulo);
        } else {
            encontrou = buscarAlbum(raiz->direita,titulo);
        }
    }
    return encontrou;  
}
ARV_ARTISTA* buscarArtista(ARV_ARTISTA *raiz,char *nome){
    ARV_ARTISTA *encontrou = NULL;
    if (raiz != NULL) {
        int compara = strcmp(nome,raiz->artista->nome);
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
        int compara = strcmp(titulo,raiz->musica->titulo);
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
        int compara = strcmp(titulo,raiz->playlist->titulo);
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
        int compara = verificaInsersao(musicaPL,raiz->musicapl);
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

int maior(int a,int b){
    return (a>b)?a:b;
}

// I - Cadastrar Artista: cadastrar os dados dos artistas organizados em uma árvore binária pelo nome do
// artista a qualquer momento, o usuário pode cadastrar um artista a qualquer momento, não permita
// cadastro repetido. 

int alturaNoArt(ARV_ARTISTA *no){
    if (no == NULL){
        return -1;
    }else{
        return no->artista->altura;
    }   
} 
int fatorBalanceamentoArt(ARV_ARTISTA *raiz){
    if (raiz){
        return alturaNoArt(raiz->esquerda) - alturaNoArt(raiz->direita);
    }else{
        return 0;
    }
}
void rotacaoEsqArt(ARV_ARTISTA **raiz){
    ARV_ARTISTA *aux = (*raiz)->direita;
    (*raiz)->direita = aux->esquerda;            
    aux->esquerda = *raiz; 
    (*raiz)->artista->altura=maior(alturaNoArt((*raiz)->esquerda),alturaNoArt((*raiz)->direita))+1;
    aux->artista->altura=maior(alturaNoArt(aux->esquerda),alturaNoArt(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirArt(ARV_ARTISTA **raiz){
    ARV_ARTISTA *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->artista->altura=maior(alturaNoArt((*raiz)->esquerda),alturaNoArt((*raiz)->direita))+1;
    aux->artista->altura=maior(alturaNoArt(aux->esquerda),alturaNoArt(aux->direita))+1;

    *raiz=aux;
}
void rotacaoDirEsqArt(ARV_ARTISTA **raiz){
    rotacaoDirArt(&(*raiz)->direita);
    rotacaoEsqArt(raiz);
}
void rotacaoEsqDirArt(ARV_ARTISTA **raiz){
    rotacaoEsqArt(&(*raiz)->esquerda);
    rotacaoDirArt(raiz);
}

void balanceamantoArt(ARV_ARTISTA **raiz){
    int fb = fatorBalanceamentoArt(*raiz);

    if (fb < -1 && fatorBalanceamentoArt((*raiz)->direita) <= 0) {
        rotacaoEsqArt(raiz);
    } else if (fb > 1 && fatorBalanceamentoArt((*raiz)->esquerda) >= 0) {
        rotacaoDirArt(raiz);
    } else if (fb > 1 && fatorBalanceamentoArt((*raiz)->esquerda) < 0) {
        rotacaoEsqDirArt(raiz);
    } else if (fb < -1 && fatorBalanceamentoArt((*raiz)->direita) > 0) {
        rotacaoDirEsqArt(raiz);
    }
}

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
    if (inserio){
        balanceamantoArt(raiz);
        (*raiz)->artista->altura= maior(alturaNoArt((*raiz)->esquerda),alturaNoArt((*raiz)->direita)) + 1;

    }   
    return inserio;
}

// II - Cadastrar Álbuns: cadastrar os dados de Álbuns de um determinado artista organizados em uma árvore
// binária pelo título do álbum a qualquer momento, lembre-se um álbum só pode ser cadastrado para um
// artista já castrado e o álbum não pode se repetir para um mesmo artista. 

int alturaNo_Alb(ARV_ALBUNS *no){
    if (no == NULL){
        return -1;
    }else{
        return no->albuns->altura;
    }   
} 
int fatorBalanceamento_Alb(ARV_ALBUNS *raiz){
    if (raiz){
        return alturaNo_Alb(raiz->esquerda) - alturaNo_Alb(raiz->direita);
    }else{
        return 0;
    }
}
void rotacaoEsq_Alb(ARV_ALBUNS **raiz){
    ARV_ALBUNS *aux = (*raiz)->direita;
    (*raiz)->direita = aux->esquerda;            
    aux->esquerda = *raiz; 
    (*raiz)->albuns->altura=maior(alturaNo_Alb((*raiz)->esquerda),alturaNo_Alb((*raiz)->direita))+1;
    aux->albuns->altura=maior(alturaNo_Alb(aux->esquerda),alturaNo_Alb(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDir_Alb(ARV_ALBUNS **raiz){
    ARV_ALBUNS *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->albuns->altura=maior(alturaNo_Alb((*raiz)->esquerda),alturaNo_Alb((*raiz)->direita))+1;
    aux->albuns->altura=maior(alturaNo_Alb(aux->esquerda),alturaNo_Alb(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirEsq_Alb(ARV_ALBUNS **raiz){
    rotacaoDir_Alb(&(*raiz)->direita);
    rotacaoEsq_Alb(raiz);
}
void rotacaoEsqDir_Alb(ARV_ALBUNS **raiz){
    rotacaoEsq_Alb(&(*raiz)->esquerda);
    rotacaoDir_Alb(raiz);
}
void balanceamanto_Alb(ARV_ALBUNS **raiz){
    int fb=fatorBalanceamento_Alb(*raiz);
    if (fb < -1 && fatorBalanceamento_Alb((*raiz)->direita) <= 0){
        rotacaoEsq_Alb(raiz);
    }else if (fb > 1 && fatorBalanceamento_Alb((*raiz)->esquerda) >= 0){
        rotacaoDir_Alb(raiz);
    }else if(fb > 1 && fatorBalanceamento_Alb((*raiz)->esquerda) < 0){
        rotacaoEsqDir_Alb(raiz);
    }else if (fb < -1 && fatorBalanceamento_Alb((*raiz)->esquerda) > 0){
        rotacaoDirEsq_Alb(raiz);
    }   
}
ARV_ALBUNS* novoAlbum(ALBUNS *album){
    ARV_ALBUNS *novo = (ARV_ALBUNS*)malloc(sizeof(ARV_ALBUNS));
    novo->albuns = album;
    novo->direita = NULL;
    novo->esquerda = NULL;
    return novo;
}
int inserirAlbuns(ARV_ALBUNS **raiz,ALBUNS *albuns){
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz=novoAlbum(albuns);
    }else if (strcmp(albuns->titulo,(*raiz)->albuns->titulo) < 0){
        inserio = inserirAlbuns(&(*raiz)->esquerda, albuns);
    }else if(strcmp(albuns->titulo,(*raiz)->albuns->titulo) > 0){
        inserio = inserirAlbuns(&(*raiz)->direita, albuns);
    }else{
        inserio = 0;
    }
    if (inserio){
       balanceamanto_Alb(raiz);
       (*raiz)->albuns->altura=maior(alturaNo_Alb((*raiz)->esquerda),alturaNo_Alb((*raiz)->direita)) + 1;
    }
    return inserio;
}

// III - Cadastrar Músicas: cadastrar as músicas de um álbum de um artista em uma árvore binária organizada
// pelo título, lembre-se uma música só pode ser cadastrada para um álbum que já existe e a música não
// pode se repetir para um mesmo álbum.

int alturaNoMusc(ARV_MUSICA *no){
    if (no == NULL){
        return -1;
    }else{
        return no->musica->altura;
    }   
} 
int fatorBalanceamentoMusc(ARV_MUSICA *raiz){
    if (raiz){
        return alturaNoMusc(raiz->esquerda) - alturaNoMusc(raiz->direita);

    }else{
        return 0;
    }
}
void rotacaoEsqMusc(ARV_MUSICA **raiz){
    ARV_MUSICA *aux = (*raiz)->direita;
    (*raiz)->direita = aux->esquerda;            
    aux->esquerda = *raiz; 
    (*raiz)->musica->altura=maior(alturaNoMusc((*raiz)->esquerda),alturaNoMusc((*raiz)->direita))+1;
    aux->musica->altura=maior(alturaNoMusc(aux->esquerda),alturaNoMusc(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirMusc(ARV_MUSICA **raiz){
    ARV_MUSICA *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->musica->altura=maior(alturaNoMusc((*raiz)->esquerda),alturaNoMusc((*raiz)->direita))+1;
    aux->musica->altura=maior(alturaNoMusc(aux->esquerda),alturaNoMusc(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirEsqMusc(ARV_MUSICA **raiz){
    rotacaoDirMusc(&(*raiz)->direita);
    rotacaoEsqMusc(raiz);
}
void rotacaoEsqDirMusc(ARV_MUSICA **raiz){
    rotacaoEsqMusc(&(*raiz)->esquerda);
    rotacaoDirMusc(raiz);
}
void balanceamantoMusc(ARV_MUSICA **raiz){
    int fb=fatorBalanceamentoMusc(*raiz);
    if (fb < -1 && fatorBalanceamentoMusc((*raiz)->direita) <= 0){
        rotacaoEsqMusc(raiz);
    }else if (fb > 1 && fatorBalanceamentoMusc((*raiz)->esquerda) >= 0){
        rotacaoDirMusc(raiz);
    }else if(fb > 1 && fatorBalanceamentoMusc((*raiz)->esquerda) < 0){
        rotacaoEsqDirMusc(raiz);
    }else if (fb < -1 && fatorBalanceamentoMusc((*raiz)->esquerda) > 0){
        rotacaoDirEsqMusc(raiz);
    }   
}
ARV_MUSICA* novoMusica(MUSICA *musica){
    ARV_MUSICA *novo = (ARV_MUSICA*)malloc(sizeof(ARV_MUSICA));
    novo->musica = musica;
    novo->direita = NULL;
    novo->esquerda = NULL;
    return novo;
}

int inserirMusica(ARV_MUSICA **raiz,MUSICA *musica){
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz=novoMusica(musica);
    }else if (strcmp(musica->titulo,(*raiz)->musica->titulo) < 0){
        inserio = inserirMusica(&(*raiz)->esquerda, musica);
    }else if(strcmp(musica->titulo,(*raiz)->musica->titulo) > 0){
        inserio = inserirMusica(&(*raiz)->direita, musica);
    }else{
        inserio = 0;
    }
    if (inserio){
        balanceamantoMusc(raiz);
        (*raiz)->musica->altura= maior(alturaNoMusc((*raiz)->esquerda),alturaNoMusc((*raiz)->direita)) + 1;
    }
    return inserio;
}

//IV - Mostrar todos os artistas cadastrados. 
void imprimirArtista(ARV_ARTISTA *raiz){
    if(raiz != NULL){
        printArtista(raiz->artista);
        imprimirArtista(raiz->esquerda);
        imprimirArtista(raiz->direita);
    }
}

//V - Mostrar todos os artistas cadastrados de um determinado tipo. 
void impArtistaTipo(ARV_ARTISTA *raiz,char *tipo){
    if(raiz != NULL){ 
        if(strcmp(raiz->artista->tipo,tipo)==0){
            printArtista(raiz->artista);
        }
        impArtistaTipo(raiz->esquerda,tipo);
        impArtistaTipo(raiz->direita,tipo);
    }
}

// VI - Mostrar todos os artistas cadastrados de um determinado estilo musical. 
void impArtistaEstilo(ARV_ARTISTA *raiz,char *estilo){
    if (raiz != NULL){
        if (strcmp(raiz->artista->estilo,estilo)==0){
            printArtista(raiz->artista);
        } 
        impArtistaEstilo(raiz->esquerda,estilo);
        impArtistaEstilo(raiz->direita,estilo); 
    } 
}

// VII - Mostrar todos os artistas cadastrados de um determinado estilo musical e tipo de artista. 
void impArtistaTipoEstilo(ARV_ARTISTA *raiz,char *tipo,char *estilo){
    if (raiz != NULL){
        if (strcmp(raiz->artista->tipo,tipo)==0 && strcmp(raiz->artista->estilo,estilo)==0){
            printArtista(raiz->artista);
        }
        impArtistaTipoEstilo(raiz->esquerda,tipo,estilo);
        impArtistaTipoEstilo(raiz->direita,tipo,estilo);
    }
}

// VIII - Mostrar todos os álbuns de um determinado artista.
void imprimirAlbuns(ARV_ALBUNS *raiz){
    if (raiz != NULL){
        imprimirAlbuns(raiz->esquerda);
        printAlbum(raiz->albuns);
        imprimirAlbuns(raiz->direita);   
    }
}

// IX Nao testada
void impAlbumAno(ARV_ALBUNS *raiz,int *ano){
    if (raiz != NULL){
        if(raiz->albuns->ano_lancamento == *ano){
            printAlbum(raiz->albuns);
        }
        impAlbumAno(raiz->esquerda,ano);
        impAlbumAno(raiz->direita,ano);
    }
}

// X - Mostrar todas as músicas de um determinado álbum de um determinado artista. 
void imprimirMusica(ARV_MUSICA *raiz){
    if(raiz != NULL){
        printMusica(raiz->musica);
        imprimirMusica(raiz->esquerda);
        imprimirMusica(raiz->direita);
    }
}

// XI - Mostrar todos os álbuns de um determinado ano de todos os artistas cadastrados.
void todosAlbumAno(ARV_ALBUNS *raiz,int *ano){
    if (raiz != NULL){
        if (raiz->albuns->ano_lancamento == *ano){
           printAlbum(raiz->albuns);
        }
        todosAlbumAno(raiz->esquerda,ano);
        todosAlbumAno(raiz->direita,ano);
    }
}
void impAlbumAnoTodos(ARV_ARTISTA *raiz,int *ano){
    if(raiz != NULL){
        if(raiz->artista->albuns != NULL){
            todosAlbumAno(raiz->artista->albuns,ano);
        }
        impAlbumAnoTodos(raiz->esquerda,ano);
        impAlbumAnoTodos(raiz->direita,ano);
    }
}
// XII


// XIII - )Criar uma árvore binária de playlists, na qual cada playlist contém um nome (organização da árvore), e
// uma árvore binária de músicas. Não permita playlist com títulos iguais. As músicas das playlists devem
// estar cadastradas na árvore de músicas de um álbum de um artista. A árvore de música da playlist deve
// conter: nome do artista, título do álbum e o título da Música

int alturaNoPlay(ARV_PLAYLIST *no){
    if (no == NULL){
        return -1;
    }else{
        return no->playlist->altura;
    }   
} 
int fatorBalanceamentoPlay(ARV_PLAYLIST *raiz){
    if (raiz){
        return alturaNoPlay(raiz->esquerda) - alturaNoPlay(raiz->direita);

    }else{
        return 0;
    }
}
void rotacaoEsqPlay(ARV_PLAYLIST **raiz){
    ARV_PLAYLIST *aux = (*raiz)->direita;
    (*raiz)->direita = aux->esquerda;            
    aux->esquerda = *raiz; 
    (*raiz)->playlist->altura=maior(alturaNoPlay((*raiz)->esquerda),alturaNoPlay((*raiz)->direita))+1;
    aux->playlist->altura=maior(alturaNoPlay(aux->esquerda),alturaNoPlay(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirPlay(ARV_PLAYLIST **raiz){
    ARV_PLAYLIST *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->playlist->altura=maior(alturaNoPlay((*raiz)->esquerda),alturaNoPlay((*raiz)->direita))+1;
    aux->playlist->altura=maior(alturaNoPlay(aux->esquerda),alturaNoPlay(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirEsqPlay(ARV_PLAYLIST **raiz){
    rotacaoDirPlay(&(*raiz)->direita);
    rotacaoEsqPlay(raiz);
}
void rotacaoEsqDirPlay(ARV_PLAYLIST **raiz){
    rotacaoEsqPlay(&(*raiz)->esquerda);
    rotacaoDirPlay(raiz);
}
void balanceamantoPlay(ARV_PLAYLIST **raiz){
    int fb=fatorBalanceamentoPlay(*raiz);
    if (fb < -1 && fatorBalanceamentoPlay((*raiz)->direita) <= 0){
        rotacaoEsqPlay(raiz);
    }else if (fb > 1 && fatorBalanceamentoPlay((*raiz)->esquerda) >= 0){
        rotacaoDirPlay(raiz);
    }else if(fb > 1 && fatorBalanceamentoPlay((*raiz)->esquerda) < 0){
        rotacaoEsqDirPlay(raiz);
    }else if (fb < -1 && fatorBalanceamentoPlay((*raiz)->esquerda) > 0){
        rotacaoDirEsqPlay(raiz);
    }   
}
ARV_PLAYLIST* novoPlayList(PLAYLIST *playlist){
    ARV_PLAYLIST *novo = (ARV_PLAYLIST*)malloc(sizeof(ARV_PLAYLIST));
    novo->playlist = playlist;
    novo->direita = NULL;
    novo->esquerda = NULL;
    return novo;
}
int inserirPlayList(ARV_PLAYLIST **raiz,PLAYLIST *playlist){ 
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz = novoPlayList(playlist);
    }else if (strcmp((*raiz)->playlist->titulo,playlist->titulo) < 0){
        inserio = inserirPlayList(&(*raiz)->esquerda,playlist);
    }else if(strcmp((*raiz)->playlist->titulo,playlist->titulo) > 0){
        inserio = inserirPlayList(&(*raiz)->direita, playlist);
    }else{
        inserio = 0;
    }
    if (inserio){
       balanceamantoPlay(raiz);
       (*raiz)->playlist->altura= maior(alturaNoPlay((*raiz)->esquerda),alturaNoPlay((*raiz)->direita)) + 1;
    }
    return inserio;
}

int alturaNoMPL(ARV_MUSICAPL *no){
    if (no == NULL){
        return -1;
    }else{
        return no->musicapl->altura;
    }   
} 
int fatorBalanceamentoMPL(ARV_MUSICAPL *raiz){
    if (raiz){
        return alturaNoMPL(raiz->esquerda) - alturaNoMPL(raiz->direita);

    }else{
        return 0;
    }
}
void rotacaoEsqMPL(ARV_MUSICAPL **raiz){
    ARV_MUSICAPL *aux = (*raiz)->direita;
    (*raiz)->direita = aux->esquerda;            
    aux->esquerda = *raiz; 
    (*raiz)->musicapl->altura=maior(alturaNoMPL((*raiz)->esquerda),alturaNoMPL((*raiz)->direita))+1;
    aux->musicapl->altura=maior(alturaNoMPL(aux->esquerda),alturaNoMPL(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirMPL(ARV_MUSICAPL **raiz){
    ARV_MUSICAPL *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->musicapl->altura=maior(alturaNoMPL((*raiz)->esquerda),alturaNoMPL((*raiz)->direita))+1;
    aux->musicapl->altura=maior(alturaNoMPL(aux->esquerda),alturaNoMPL(aux->direita))+1;
    *raiz=aux;
}
void rotacaoEsqDirMPL(ARV_MUSICAPL **raiz){
    rotacaoEsqMPL(&(*raiz)->esquerda);
    rotacaoDirMPL(raiz);
}
void rotacaoDirEsqMPL(ARV_MUSICAPL **raiz){
    rotacaoDirMPL(&(*raiz)->direita);
    rotacaoEsqMPL(raiz);
}
void balanceamantoMPL(ARV_MUSICAPL **raiz){
    int fb=fatorBalanceamentoMPL(*raiz);
    if (fb < -1 && fatorBalanceamentoMPL((*raiz)->direita) <= 0){
        rotacaoEsqMPL(raiz);
    }else if (fb > 1 && fatorBalanceamentoMPL((*raiz)->esquerda) >= 0){
        rotacaoDirMPL(raiz);
    }else if(fb > 1 && fatorBalanceamentoMPL((*raiz)->esquerda) < 0){
        rotacaoEsqDirMPL(raiz);
    }else if (fb < -1 && fatorBalanceamentoMPL((*raiz)->esquerda) > 0){
        rotacaoDirEsqMPL(raiz);
    }   
}
ARV_MUSICAPL* novoMucicaPL(MUSICAPL *musicaPL){
    ARV_MUSICAPL *novo = (ARV_MUSICAPL*)malloc(sizeof(ARV_MUSICAPL));
    novo->musicapl = musicaPL;
    novo->direita = NULL;
    novo->esquerda = NULL;
    return novo;
}
int inserirMusicaPL(ARV_MUSICAPL **raiz,MUSICAPL *musicapl){
    int inserio = 1; 
    if (*raiz == NULL) {
        *raiz = novoMucicaPL(musicapl);
    }else if (verificaInsersao((*raiz)->musicapl,musicapl) < 0){
        inserio = inserirMusicaPL(&(*raiz)->esquerda,musicapl);
    }else if(verificaInsersao((*raiz)->musicapl,musicapl) > 0){
        inserio = inserirMusicaPL(&(*raiz)->direita,musicapl);
    }else{
        inserio = -1;
    }
    if (inserio){
        balanceamantoMPL(raiz);
        (*raiz)->musicapl->altura= maior(alturaNoMPL((*raiz)->esquerda),alturaNoMPL((*raiz)->direita)) + 1;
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






