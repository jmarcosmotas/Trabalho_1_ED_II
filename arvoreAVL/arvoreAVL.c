#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvoreAVL.h"

int verificaInsersao(MUSICAPL *noAtual,MUSICAPL *musicapl){
    int compara = strcasecmp(noAtual->artista,musicapl->artista);
    if(compara != 0)return compara;
    compara = strcasecmp(noAtual->album,musicapl->album);
    if(compara != 0)return compara;
    return strcasecmp(noAtual->musica,musicapl->musica);   
}
int maior(int a, int b){
    if(a > b)
        return a;
    else
        return b;
}

ARV_ALBUNS* buscarAlbum(ARV_ALBUNS *raiz,char *titulo){
    ARV_ALBUNS *encontrou = NULL;
    if (raiz != NULL) {
        int compara = strcasecmp(titulo,raiz->albuns->titulo);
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
        int compara = strcasecmp(nome,raiz->artista->nome);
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
        int compara = strcasecmp(titulo,raiz->musica->titulo);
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
        int compara = strcasecmp(titulo,raiz->playlist->titulo);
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

// I - Cadastrar Artista: cadastrar os dados dos artistas organizados em uma árvore binária pelo nome do
// artista a qualquer momento, o usuário pode cadastrar um artista a qualquer momento, não permita
// cadastro repetido. 

int alturaNoArt(ARV_ARTISTA *no){
    if (no == NULL){
        return -1;
    }else{
        return no->altura;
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
    (*raiz)->altura=maior(alturaNoArt((*raiz)->esquerda),alturaNoArt((*raiz)->direita))+1;
    aux->altura=maior(alturaNoArt(aux->esquerda),alturaNoArt(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirArt(ARV_ARTISTA **raiz){
    ARV_ARTISTA *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->altura=maior(alturaNoArt((*raiz)->esquerda),alturaNoArt((*raiz)->direita))+1;
    aux->altura=maior(alturaNoArt(aux->esquerda),alturaNoArt(aux->direita))+1;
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
    if(novo){
        novo->artista = artista;
        novo->direita = NULL;
        novo->esquerda = NULL;
        novo->altura=0;
    }
    return novo;
}
int inserirArtista(ARV_ARTISTA **raiz,ARTISTA *artista){
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz = novoArtista(artista);
        if(*raiz == NULL)
            inserio = -1;
    }else if (strcasecmp(artista->nome,(*raiz)->artista->nome) < 0){
        inserio = inserirArtista(&(*raiz)->esquerda, artista);
    }else if(strcasecmp(artista->nome,(*raiz)->artista->nome) > 0){
        inserio = inserirArtista(&(*raiz)->direita, artista);
    }else{
        inserio = 0;
    }
    if (inserio == 1){
        (*raiz)->altura= maior(alturaNoArt((*raiz)->esquerda),alturaNoArt((*raiz)->direita)) + 1;
        balanceamantoArt(raiz);
    }   
    return inserio;
}

// II - Cadastrar Álbuns: cadastrar os dados de Álbuns de um determinado artista organizados em uma árvore
// binária pelo título do álbum a qualquer momento, lembre-se um álbum só pode ser cadastrado para um
// artista já castrado e o álbum não pode se repetir para um mesmo artista. 

int alturaNoAlb(ARV_ALBUNS *no){
    if (no == NULL){
        return -1;
    }else{
        return no->altura;
    }   
} 
int fatorBalanceamentoAlb(ARV_ALBUNS *raiz){
    if (raiz){
        return alturaNoAlb(raiz->esquerda) - alturaNoAlb(raiz->direita);
    }else{
        return 0;
    }
}
void rotacaoEsqAlb(ARV_ALBUNS **raiz){
    ARV_ALBUNS *aux = (*raiz)->direita;
    (*raiz)->direita = aux->esquerda;            
    aux->esquerda = *raiz; 
    (*raiz)->altura=maior(alturaNoAlb((*raiz)->esquerda),alturaNoAlb((*raiz)->direita))+1;
    aux->altura=maior(alturaNoAlb(aux->esquerda),alturaNoAlb(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirAlb(ARV_ALBUNS **raiz){
    ARV_ALBUNS *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->altura=maior(alturaNoAlb((*raiz)->esquerda),alturaNoAlb((*raiz)->direita))+1;
    aux->altura=maior(alturaNoAlb(aux->esquerda),alturaNoAlb(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirEsqAlb(ARV_ALBUNS **raiz){
    rotacaoDirAlb(&(*raiz)->direita);
    rotacaoEsqAlb(raiz);
}
void rotacaoEsqDirAlb(ARV_ALBUNS **raiz){
    rotacaoEsqAlb(&(*raiz)->esquerda);
    rotacaoDirAlb(raiz);
}
void balanceamantoAlb(ARV_ALBUNS **raiz){
    int fb=fatorBalanceamentoAlb(*raiz);
    if (fb < -1 && fatorBalanceamentoAlb((*raiz)->direita) <= 0){
        rotacaoEsqAlb(raiz);
    }else if (fb > 1 && fatorBalanceamentoAlb((*raiz)->esquerda) >= 0){
        rotacaoDirAlb(raiz);
    }else if(fb > 1 && fatorBalanceamentoAlb((*raiz)->esquerda) < 0){
        rotacaoEsqDirAlb(raiz);
    }else if (fb < -1 && fatorBalanceamentoAlb((*raiz)->direita) > 0){
        rotacaoDirEsqAlb(raiz);
    }   
}
ARV_ALBUNS* novoAlbum(ALBUNS *album){
    ARV_ALBUNS *novo = (ARV_ALBUNS*)malloc(sizeof(ARV_ALBUNS));
    if (novo){
        novo->albuns = album;
        novo->direita = NULL;
        novo->esquerda = NULL;
        novo->altura=0;
    }
    return novo;
}
int inserirAlbuns(ARV_ALBUNS **raiz,ALBUNS *albuns){
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz=novoAlbum(albuns);
        if (*raiz == NULL)
            inserio = -1;
    }else if (strcasecmp(albuns->titulo,(*raiz)->albuns->titulo) < 0){
        inserio = inserirAlbuns(&(*raiz)->esquerda, albuns);
    }else if(strcasecmp(albuns->titulo,(*raiz)->albuns->titulo) > 0){
        inserio = inserirAlbuns(&(*raiz)->direita, albuns);
    }else{
        inserio = 0;
    }
    if (inserio == 1){
        (*raiz)->altura=maior(alturaNoAlb((*raiz)->esquerda),alturaNoAlb((*raiz)->direita)) + 1;
       balanceamantoAlb(raiz);
       
    }
    return inserio;
}
int adicionarAlbum(ARV_ARTISTA *arv_artista,char *artista,ALBUNS *album){ 
    ARV_ARTISTA *busca_artista = buscarArtista(arv_artista,artista);
    if(busca_artista){
        int retorno =inserirAlbuns(&busca_artista->artista->albuns,album);   
        if (retorno == 1){
            busca_artista->artista->quant_albuns+=1;
            return 1;
        }else{
            return retorno;
        }
    }else{
        return -2;
    }
}

// III - Cadastrar Músicas: cadastrar as músicas de um álbum de um artista em uma árvore binária organizada
// pelo título, lembre-se uma música só pode ser cadastrada para um álbum que já existe e a música não
// pode se repetir para um mesmo álbum.

int alturaNoMusc(ARV_MUSICA *no){
    if (no == NULL){
        return -1;
    }else{
        return no->altura;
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
    (*raiz)->altura=maior(alturaNoMusc((*raiz)->esquerda),alturaNoMusc((*raiz)->direita))+1;
    aux->altura=maior(alturaNoMusc(aux->esquerda),alturaNoMusc(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirMusc(ARV_MUSICA **raiz){
    ARV_MUSICA *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->altura=maior(alturaNoMusc((*raiz)->esquerda),alturaNoMusc((*raiz)->direita))+1;
    aux->altura=maior(alturaNoMusc(aux->esquerda),alturaNoMusc(aux->direita))+1;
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
    if(novo){
        novo->musica = musica;
        novo->direita = NULL;
        novo->esquerda = NULL;
        novo->altura=0;
    }
    return novo;
}
int inserirMusica(ARV_MUSICA **raiz,MUSICA *musica){
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz=novoMusica(musica);
        if (*raiz == NULL)
            inserio = -1;
    }else if (strcasecmp(musica->titulo,(*raiz)->musica->titulo) < 0){
        inserio = inserirMusica(&(*raiz)->esquerda, musica);
    }else if(strcasecmp(musica->titulo,(*raiz)->musica->titulo) > 0){
        inserio = inserirMusica(&(*raiz)->direita, musica);
    }else{
        inserio = 0;
    }
    if (inserio == 1){
        (*raiz)->altura= maior(alturaNoMusc((*raiz)->esquerda),alturaNoMusc((*raiz)->direita)) + 1;
        balanceamantoMusc(raiz);
    }
    return inserio;
}
int adicionarMusica(ARV_ARTISTA *arv_artista,char *artista,char *album,MUSICA *musica){
    ARV_ARTISTA *busca_artista = buscarArtista(arv_artista,artista);
    if (busca_artista){
        ARV_ALBUNS *buscar_album = buscarAlbum(busca_artista->artista->albuns,album);
        if (buscar_album){
            int retorno= inserirMusica(&buscar_album->albuns->musicas,musica);
            if (retorno){
                buscar_album->albuns->quant_musica+=1;
                return 1;
            }else{
                return retorno;
            }
        }else{
            return -2;
        }
    }else{
        return -3;
    } 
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
int impArtistaTipo(ARV_ARTISTA *raiz,char *tipo){
    int i =1;
    if(raiz != NULL){ 
        if(strcasecmp(raiz->artista->tipo,tipo)==0){
            printArtista(raiz->artista);
            i = 0;
        }
        if(impArtistaTipo(raiz->esquerda,tipo)==0) i = 0;
        if(impArtistaTipo(raiz->direita,tipo)==0) i = 0;
    }
    return i;
}

// VI - Mostrar todos os artistas cadastrados de um determinado estilo musical. 
int impArtistaEstilo(ARV_ARTISTA *raiz, char *estilo){
    int i = 1;
    if (raiz != NULL){
        if (strcasecmp(raiz->artista->estilo,estilo) == 0){
            printArtista(raiz->artista);
            i=0;
        }
        if(impArtistaEstilo(raiz->esquerda, estilo)==0) i = 0;
        if (impArtistaEstilo(raiz->direita, estilo)==0) i = 0;
    }
    return i;
}

// VII - Mostrar todos os artistas cadastrados de um determinado estilo musical e tipo de artista. 
int impArtistaTipoEstilo(ARV_ARTISTA *raiz,char *tipo,char *estilo){
    int i=1;
    if (raiz != NULL){
        if (strcasecmp(tipo,raiz->artista->tipo)==0 && strcasecmp(estilo,raiz->artista->estilo)==0){
            printArtista(raiz->artista);
            i=0;
        }
        if( impArtistaTipoEstilo(raiz->esquerda,tipo,estilo)==0) i = 0;
        if (impArtistaTipoEstilo(raiz->direita,tipo,estilo)==0) i = 0;
    }
    return i;
}

// VIII - Mostrar todos os álbuns de um determinado artista.
void impAlbuns(ARV_ALBUNS *raiz){
    if (raiz != NULL){
        printAlbum(raiz->albuns);
        impAlbuns(raiz->esquerda);
        impAlbuns(raiz->direita);   
    }
}
int imprimirAlbuns(ARV_ARTISTA *arv_artista,char *nome){
    int i;
    ARV_ARTISTA *buscar_artista = buscarArtista(arv_artista,nome);
    if (buscar_artista->artista->albuns){
        impAlbuns(buscar_artista->artista->albuns);
        i = 0;
    }else{
        i = 1;
    }
    return i;
}

// IX - Mostrar todos os álbuns de um determinado ano de um artista. 
void impAlbumAno(ARV_ALBUNS *raiz,int *ano){
    if (raiz != NULL){
        if(raiz->albuns->ano_lancamento == *ano){
            printAlbum(raiz->albuns);
        }
        impAlbumAno(raiz->esquerda,ano);
        impAlbumAno(raiz->direita,ano);
    }
}
int imprimirAlbumAno(ARV_ARTISTA *arv_artista,char *nome,int *ano){
    int i;
    ARV_ARTISTA *buscar_artista = buscarArtista(arv_artista,nome);
    if (buscar_artista->artista->albuns){
        impAlbumAno(buscar_artista->artista->albuns,ano);
        i = 0;
    }else{
        i = 1;
    }
    return i;
}

// X - Mostrar todas as músicas de um determinado álbum de um determinado artista. 
void impMusica(ARV_MUSICA *raiz){
    if(raiz != NULL){
        // printMusica(raiz->musica);
        impMusica(raiz->esquerda);
        impMusica(raiz->direita);
    }
}
int imprimirMusica(ARV_ARTISTA *arv_artista,char *nome,char *titulo){
    ARV_ARTISTA *buscar_artista = buscarArtista(arv_artista,nome);
    if (buscar_artista){
        ARV_ALBUNS *buscar_album = buscarAlbum(buscar_artista->artista->albuns,titulo);
        if (buscar_album){
            if (buscar_album->albuns->musicas != NULL){
                impMusica(buscar_album->albuns->musicas);
                return 1;
            }else{
                return 0;
            }   
        }else{
            return -1;
        }
    }else{
        return -2;
    } 
}

// XI - Mostrar todos os álbuns de um determinado ano de todos os artistas cadastrados.
int todosAlbumAno(ARV_ALBUNS *raiz,int *ano){
    int i = 1;
    if (raiz != NULL){
        if (raiz->albuns->ano_lancamento == *ano){
           printAlbum(raiz->albuns);
           i = 0;
        }
        if(todosAlbumAno(raiz->esquerda,ano)==0) i = 0;
        if(todosAlbumAno(raiz->direita,ano) == 0) i = 0;
    }
    return i;
}
int impAlbumAnoTodos(ARV_ARTISTA *raiz,int *ano){
    int i=1;
    if(raiz != NULL){
        if(raiz->artista->albuns != NULL){
            if (todosAlbumAno(raiz->artista->albuns, ano) == 0) i = 0;
        }
        if (impAlbumAnoTodos(raiz->esquerda,ano)==0) i=0;
        if (impAlbumAnoTodos(raiz->direita,ano)==0) i = 0;
    }
    return i;
}

// XII - )Mostrar os dados de uma determinada Música (usuário entrar com o título da música): nome artista,
// título do álbum, ano de lançamento.
int encontraMusica(ARV_ALBUNS *arv_album,char *titulo,char *nome){
    int encontro=1;
    if (arv_album != NULL){
        if(arv_album->albuns->musicas != NULL){
            if (buscarMusica(arv_album->albuns->musicas,titulo)){
                printf("Titulo da Musica: %s    Nome do Artista: %s     Titulo do Album: %s     Ano de lancamento: %d\n",titulo,nome,arv_album->albuns->titulo,arv_album->albuns->ano_lancamento);
                encontro = 0;
            }
        }
        if(encontraMusica(arv_album->esquerda,titulo,nome)==0) encontro = 0;
        if(encontraMusica(arv_album->direita,titulo,nome)==0) encontro = 0;
    }
    return encontro;
}
int dadosMusica(ARV_ARTISTA *arv_artista,char *titulo){
    int i = 1;
    if (arv_artista != NULL){
        if(arv_artista->artista->albuns != NULL){
            if(encontraMusica(arv_artista->artista->albuns,titulo,arv_artista->artista->nome)) i = 0;
        } 
        if(dadosMusica(arv_artista->esquerda,titulo)==0)i=0;    
        if(dadosMusica(arv_artista->direita,titulo)==0)i=0;    
    }
    return i;
}
// XIII - )Criar uma árvore binária de playlists, na qual cada playlist contém um nome (organização da árvore), e
// uma árvore binária de músicas. Não permita playlist com títulos iguais. As músicas das playlists devem
// estar cadastradas na árvore de músicas de um álbum de um artista. A árvore de música da playlist deve
// conter: nome do artista, título do álbum e o título da Música

int alturaNoPlay(ARV_PLAYLIST *no){
    if (no == NULL){
        return -1;
    }else{
        return no->altura;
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
    (*raiz)->altura=maior(alturaNoPlay((*raiz)->esquerda),alturaNoPlay((*raiz)->direita))+1;
    aux->altura=maior(alturaNoPlay(aux->esquerda),alturaNoPlay(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirPlay(ARV_PLAYLIST **raiz){
    ARV_PLAYLIST *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->altura=maior(alturaNoPlay((*raiz)->esquerda),alturaNoPlay((*raiz)->direita))+1;
    aux->altura=maior(alturaNoPlay(aux->esquerda),alturaNoPlay(aux->direita))+1;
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
    }else if (fb < -1 && fatorBalanceamentoPlay((*raiz)->direita) > 0){
        rotacaoDirEsqPlay(raiz);
    }   
}
ARV_PLAYLIST* novoPlayList(PLAYLIST *playlist){
    ARV_PLAYLIST *novo = (ARV_PLAYLIST*)malloc(sizeof(ARV_PLAYLIST));
    if(novo){
        novo->playlist = playlist;
        novo->direita = NULL;
        novo->esquerda = NULL;
        novo->altura=0;
    }
    return novo;
}
int inserirPlayList(ARV_PLAYLIST **raiz,PLAYLIST *playlist){ 
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz = novoPlayList(playlist);
    }else if (strcasecmp(playlist->titulo,(*raiz)->playlist->titulo) < 0){
        inserio = inserirPlayList(&(*raiz)->esquerda,playlist);
    }else if(strcasecmp(playlist->titulo,(*raiz)->playlist->titulo) > 0){
        inserio = inserirPlayList(&(*raiz)->direita, playlist);
    }else{
        inserio = 0;
    }
    if (inserio){ 
        (*raiz)->altura= maior(alturaNoPlay((*raiz)->esquerda),alturaNoPlay((*raiz)->direita)) + 1;
        balanceamantoPlay(raiz);
    }
    return inserio;
}


int alturaNoMPL(ARV_MUSICAPL *no){
    if (no == NULL){
        return -1;
    }else{
        return no->altura;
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
    (*raiz)->altura=maior(alturaNoMPL((*raiz)->esquerda),alturaNoMPL((*raiz)->direita))+1;
    aux->altura=maior(alturaNoMPL(aux->esquerda),alturaNoMPL(aux->direita))+1;
    *raiz=aux;
}
void rotacaoDirMPL(ARV_MUSICAPL **raiz){
    ARV_MUSICAPL *aux = (*raiz)->esquerda;
    (*raiz)->esquerda=aux->direita;
    aux->direita=*raiz;
    (*raiz)->altura=maior(alturaNoMPL((*raiz)->esquerda),alturaNoMPL((*raiz)->direita))+1;
    aux->altura=maior(alturaNoMPL(aux->esquerda),alturaNoMPL(aux->direita))+1;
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
    }else if (fb < -1 && fatorBalanceamentoMPL((*raiz)->direita) > 0){
        rotacaoDirEsqMPL(raiz);
    }   
}
ARV_MUSICAPL* novoMucicaPL(MUSICAPL *musicaPL){
    ARV_MUSICAPL *novo = (ARV_MUSICAPL*)malloc(sizeof(ARV_MUSICAPL));
    if(novo){
        novo->musicapl = musicaPL;
        novo->direita = NULL;
        novo->esquerda = NULL;
        novo->altura=0;
    }
    return novo;
}
int inserirMusicaPL(ARV_MUSICAPL **raiz,MUSICAPL *musicapl){
    int inserio = 1; 
    if (*raiz == NULL) {
        *raiz = novoMucicaPL(musicapl);
        if(*raiz == NULL)
            inserio = 0;
    }else if (verificaInsersao((*raiz)->musicapl,musicapl) < 0){
        inserio = inserirMusicaPL(&(*raiz)->esquerda,musicapl);
    }else if(verificaInsersao((*raiz)->musicapl,musicapl) > 0){
        inserio = inserirMusicaPL(&(*raiz)->direita,musicapl);
    }else{
        inserio = -1;
    }
    if (inserio == 1){
        (*raiz)->altura= maior(alturaNoMPL((*raiz)->esquerda),alturaNoMPL((*raiz)->direita)) + 1; 
        balanceamantoMPL(raiz);
    }
    return inserio;
}
int inserirMusicaPlayList(ARV_ARTISTA *arv_artista,ARV_PLAYLIST *playlista,char *artista,char *album,char *musica){
    ARV_ARTISTA *buscar_artista=buscarArtista(arv_artista,artista);
    if (buscar_artista){
        ARV_ALBUNS *buscar_album=buscarAlbum(buscar_artista->artista->albuns,album);
        if (buscar_album){
            ARV_MUSICA *buscar_musica=buscarMusica(buscar_album->albuns->musicas,musica);
            if (buscar_musica){
                MUSICAPL *musicaPL=(MUSICAPL*)malloc(sizeof(MUSICAPL));
                if (musicaPL){
                    strcpy(musicaPL->artista,buscar_artista->artista->nome);
                    strcpy(musicaPL->album,buscar_album->albuns->titulo);
                    strcpy(musicaPL->musica,buscar_musica->musica->titulo);
                    int retorno=inserirMusicaPL(&playlista->playlist->musicaPL,musicaPL);
                    return retorno;
                }else{
                    return -2;
                }    
            }else{
                return -3;
            } 
        }else{
            return -4;
        }
    }else{
        return -5;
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
int imprimirPlayList(ARV_PLAYLIST *raiz,char *titulo){
    int i;
    ARV_PLAYLIST *buscar_playlist=buscarPlayList(raiz,titulo);
    if (buscar_playlist){
        if (buscar_playlist->playlist->musicaPL){
            imprimirMuscPlayList(buscar_playlist->playlist->musicaPL);
            i = 1;
        }else{
            i = 0;
        }   
    }else{
        i = -1;
    }  
    return i;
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
            }else if ((*raiz)->direita != NULL && (*raiz)->esquerda != NULL){ 
                ARV_MUSICAPL *paiMenor = *raiz;
                ARV_MUSICAPL *menor = (*raiz)->direita;
                while (menor->esquerda != NULL) {
                    paiMenor = menor;
                    menor = menor->esquerda;
                }
                if (paiMenor != *raiz) {
                    paiMenor->esquerda = menor->direita;
                    menor->direita = (*raiz)->direita;
                }
                menor->esquerda = (*raiz)->esquerda;
                aux = *raiz;
                *raiz = menor;  
            } else {
                ARV_MUSICAPL *folha;
                if ((*raiz)->esquerda != NULL) folha = (*raiz)->esquerda;
                else folha = (*raiz)->direita;
                aux=*raiz;
                *raiz=folha;
            }
            free(aux->musicapl);
            free(aux);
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
    if (removeu && *raiz){
        (*raiz)->altura= maior(alturaNoMPL((*raiz)->esquerda),alturaNoMPL((*raiz)->direita)) + 1; 
        balanceamantoMPL(raiz);
    }
    return removeu;
}

// XVI - Permita remover uma playlist, lembre-se de remover a árvore binária da playlist também. 
void freeArvMusicaPL(ARV_MUSICAPL **raiz){
    if(*raiz != NULL){
        freeArvMusicaPL(&(*raiz)->esquerda);
        freeArvMusicaPL(&(*raiz)->direita);
        free((*raiz)->musicapl);
        free(*raiz);
        *raiz =NULL;
    }
} 
int removerPlayList(ARV_PLAYLIST **raiz, char *titulo) {
    int removeu=1;
    if (*raiz != NULL) {
        int compara = strcasecmp(titulo,(*raiz)->playlist->titulo);  
        if(compara == 0){
            freeArvMusicaPL(&(*raiz)->playlist->musicaPL);
            ARV_PLAYLIST *aux;
            if ((*raiz)->direita == NULL && (*raiz)->esquerda == NULL){ 
                aux=*raiz;
                *raiz = NULL;
            }else if ((*raiz)->direita != NULL && (*raiz)->esquerda != NULL){ 
                ARV_PLAYLIST *paiMenor = *raiz;
                ARV_PLAYLIST *menor = (*raiz)->direita;
                while (menor->esquerda != NULL) {
                    paiMenor = menor;
                    menor = menor->esquerda;
                }
                if (paiMenor != *raiz) {
                    paiMenor->esquerda = menor->direita;
                    menor->direita = (*raiz)->direita;
                }
                menor->esquerda = (*raiz)->esquerda;
                aux = *raiz;
                *raiz = menor;   
            } else {
                ARV_PLAYLIST *folha;
                if ((*raiz)->esquerda != NULL) folha = (*raiz)->esquerda;
                else folha = (*raiz)->direita;
                aux=*raiz;
                *raiz=folha;
                
            }
            free(aux->playlist);
            free(aux);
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
    if (removeu && *raiz){   
        (*raiz)->altura= maior(alturaNoPlay((*raiz)->esquerda),alturaNoPlay((*raiz)->direita)) + 1;
        balanceamantoPlay(raiz);
    }
    return removeu;
}

// XVIII - Permita remover uma música de um determinado álbum de um determinado artista. Lembre-se só
// poderá ser removida se não fizer parte de nenhuma playlist. 

int removerMusica(ARV_MUSICA **raiz,char *titulo) {
    int removeu=1;
    if (*raiz != NULL) {
        int compara = strcasecmp(titulo,(*raiz)->musica->titulo);  
        if(compara == 0){
            ARV_MUSICA *aux;
            if ((*raiz)->direita == NULL && (*raiz)->esquerda == NULL){ 
                aux=*raiz;
                *raiz = NULL; 
            }else if ((*raiz)->direita != NULL && (*raiz)->esquerda != NULL){ 
                ARV_MUSICA *paiMenor = *raiz;
                ARV_MUSICA *menor = (*raiz)->direita;
                while (menor->esquerda) {
                    paiMenor = menor;
                    menor = menor->esquerda;
                }
                if (paiMenor != *raiz) {
                    paiMenor->esquerda = menor->direita;
                    menor->direita = (*raiz)->direita;
                }
                menor->esquerda = (*raiz)->esquerda;
                aux = *raiz;
                *raiz = menor;   
            } else {
                ARV_MUSICA *folha;
                if ((*raiz)->esquerda != NULL) folha = (*raiz)->esquerda;
                else folha = (*raiz)->direita;
                aux=*raiz;
                *raiz=folha;
                
            }
            free(aux->musica);
            free(aux);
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
    if (removeu && *raiz){
        (*raiz)->altura= maior(alturaNoMusc((*raiz)->esquerda),alturaNoMusc((*raiz)->direita)) + 1;
        balanceamantoMusc(raiz);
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
int encontraRemoveMusica(ARV_ARTISTA *avr_artista,ARV_PLAYLIST *arv_playlist,MUSICAPL *musicaPl){
    if(verificaMuscaPlayList(arv_playlist,musicaPl)){
        ARV_ARTISTA *buscar_artista = buscarArtista(avr_artista,musicaPl->artista);
        if (buscar_artista){
            ARV_ALBUNS *buscar_album = buscarAlbum(buscar_artista->artista->albuns,musicaPl->album);
            if (buscar_album){
                int retorno = removerMusica(&buscar_album->albuns->musicas,musicaPl->musica);
                if (retorno){
                    buscar_album->albuns->quant_musica-=1;
                    return 1;
                }else{
                    return 0;
                }
            }else{
                return -1;
            }
        }else{
            return -2;
        }
    }else{
        return -3;
    }
} 


// Funçoes adicionais
void freeArtista(ARV_ARTISTA **raiz) {
    if (*raiz != NULL) {
        freeArtista(&(*raiz)->esquerda);
        freeArtista(&(*raiz)->direita);
        free((*raiz)->artista);
        free(*raiz);
        *raiz = NULL; 
    }
}


