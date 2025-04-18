#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvoreBinaria.h"

#define TAMANHO 50
// I
void adicionar_artista(ARV_ARTISTA **arv_artista){
    ARTISTA *artista=(ARTISTA*)malloc(sizeof(ARTISTA));  
    printf("---CADASTRAR ARTISTA---\nNome do Artista: ");
    scanf(" %49[^\n]",artista->nome);
    printf("Tipo: ");
    scanf(" %49[^\n]",artista->tipo);
    printf("Estilo Musical: ");
    scanf(" %49[^\n]",artista->estilo);
    artista->quant_albuns=0;
    artista->albuns=NULL;
    int retorno = inserirArtista(arv_artista,artista);

    if (retorno) printf("\n\nArtista %s inserido com sucesso!",artista->nome);
    else printf("\n\nArtista %s ja existe",artista->nome);
  
}
// II
void adicionar_albuns(ARV_ARTISTA *arv_artista){
    if(arv_artista){
        char string[TAMANHO];
        ALBUNS *albuns=(ALBUNS*)malloc(sizeof(ALBUNS)); 
        printf("--- CADASTRAR ALBUNS ---\nBuscar artista\nNome do artista: ");
        scanf(" %49[^\n]",string);
        ARV_ARTISTA *busca_artista = buscarArtista(arv_artista,string);
        if(busca_artista){
            printf("\n--- DIGITE AS INFORMACOES DO ALBUM ---\n\nTitulo do album: ");
            scanf(" %49[^\n]",albuns->titulo);
            printf("Ana de Lancamento: ");
            scanf(" %d",&albuns->ano_lancamento);
            albuns->quant_musica=0;
            albuns->musicas=NULL;      
            int retorno =inserirAlbuns(&busca_artista->artista->albuns,albuns);
            if (retorno){
                busca_artista->artista->quant_albuns+=1;
                printf("\n\nAlbum %s inserido com sucesso!",albuns->titulo);
            } 
            else {
                printf("\n\nAlbum %s ja existe",albuns->titulo);
            }
        }else{
            printf("\n\nArtista nao encontrado");
        }
    }else{
        printf("\n\nNenhum artista cadastrado");
    }
}
// III
void adicionar_musica(ARV_ARTISTA *arv_artista){
    if(arv_artista){
        char string[TAMANHO];
        printf("--- ADICIONAR MUSICA ---\n\nDigite o nome do artista: ");
        scanf("%s",string);
        ARV_ARTISTA *buscar_artista=buscarArtista(arv_artista,string);
        if (buscar_artista){
            printf("Digite o titulo do Album: ");
            scanf("%s",string);
            ARV_ALBUNS *buscar_albuns=buscarAlbum(buscar_artista->artista->albuns,string);
            if(buscar_albuns){
                printf("\n--- DIGITE AS INFORMACOES DA MUSICA ---\n\nTitulo do musica: ");
                MUSICA *musica=(MUSICA*)malloc(sizeof(MUSICA));  
                scanf("%s",musica->titulo);
                printf("Minutos: ");
                scanf("%f",&musica->quant_munitos);
                int retorno = inserirMusica(&buscar_albuns->albuns->musicas,musica);
                if (retorno){
                    buscar_albuns->albuns->quant_musica+=1;
                    printf("\n\nMusica %s inserido com sucesso!",musica->titulo);
                }else{
                    printf("\n\nMusica %s ja existe",musica->titulo);
                } 
            }else{
                printf("\n\nAlbum nao encontrada");
            }
        }else{
            printf("\n\nArtista nao encontrado");
        } 
    }else{
        printf("\n\nNenhum artista cadastrado");
    }
}
// IV
void imprimir_artista(ARV_ARTISTA *arv_artista){
    printf("\n\n");
    if(arv_artista != NULL){
        printf("--- ARTISTAS ---\n\n");
        imprimirArtista(arv_artista);
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    }
}
// V
void imp_art_tipo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char tipo[TAMANHO];
        printf("Tipo de Artista: ");
        scanf("%s",tipo);
        printf("--- ARTISTAS ---\n\n");
        impArtistaTipo(arv_artista,tipo);
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    } 
}
// VI
void imp_art_estilo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char estilo[TAMANHO];
        printf("Estilo musical: ");
        scanf("%s",estilo);
        printf("--- ARTISTAS ---\n\n");
        impArtistaEstilo(arv_artista,estilo);

    }else{
        printf("\n\nNenhum Artista Cadastrado");
    } 
}
// VII
void  imp_art_tipo_estilo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char tipo[TAMANHO]; 
        char estilo[TAMANHO];
        printf("Tipo: ");
        scanf("%s",tipo);
        printf("Estilo: ");
        scanf("%s",estilo);
        impArtistaTipoEstilo(arv_artista,tipo,estilo);
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    } 
}
// VIII
void imprimir_albuns(ARV_ARTISTA *arv_artista){
    printf("\n\n");
    char string[TAMANHO];
    printf("---BUSCAR ALBUNS---\nNome do artista: ");
    scanf(" %49[^\n]",string);
    ARV_ARTISTA *busca_artista = buscarArtista(arv_artista,string);
    if (busca_artista){
        if(busca_artista->artista->albuns){
            printf("\n\n--- ALBUNS ---\n\n");
            imprimirAlbuns(busca_artista->artista->albuns);
        }else{
            printf("\n\nArtista nao possui album");
        }
    }else{
        printf("\n\nArtista nao encontrado");
    }
}
// IX - revisar
void imp_art_ano(ARV_ARTISTA *arv_artista){
    if(arv_artista){
        char nome[TAMANHO];
        scanf(" %49[^\n]",nome);
        ARV_ARTISTA *buscar_artista = buscarArtista(arv_artista,nome);
        if (buscar_artista){
            int ano;
            scanf(" %d",&ano);
            impAlbumAno(buscar_artista->artista->albuns,&ano);

        }else{
            printf("\n\nArtista nao encontrado");
        }
    }
}
// X
void imprimir_musica(ARV_ARTISTA *arv_artista){ 

    char string[TAMANHO];
    printf("---BUSCAR ALBUNS---\nNome do artista: ");
    scanf(" %49[^\n]",string);
    ARV_ARTISTA *buscar_artista = buscarArtista(arv_artista,string);
    if (buscar_artista){
        printf("Nome do Album: ");
        scanf("%s",string);
        ARV_ALBUNS *buscar_albuns=buscarAlbum(buscar_artista->artista->albuns,string);
        if(buscar_albuns){
            printf("\n\n--- MUSICAS ---\n");
            imprimirMusica(buscar_albuns->albuns->musicas);
        }else{
            printf("\n\nAlbum nao encontrada");
        }
    }else{
        printf("\n\nArtista nao encontrado");
    }
}
// XI
void imp_album_ano_(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        int ano;
        scanf("%d",&ano);
        impAlbumAnoTodos(arv_artista,&ano);
    
    }else{
        printf("Artista nao encontrado");
    }
}

// XIII
void adicionar_playList(ARV_PLAYLIST **arv_playlist){
    PLAYLIST *playlist = (PLAYLIST*)malloc(sizeof(PLAYLIST));
    printf("--- CADASTRA PLAYLIST ---\nDigite o titulo de playlist: ");
    scanf(" %49[^\n]",playlist->titulo);
    playlist->musicaPL=NULL;
    int retorno = inserirPlayList(arv_playlist,playlist);
    if(retorno){
        printf("\n\nPlaylist %s inserido com sucesso!",playlist->titulo);
    }else{
        printf("\n\nPlaylist %s ja existe",playlist->titulo); 
    }
}

void adicionar_musica_playlist(ARV_ARTISTA *arv_artista,ARV_PLAYLIST *arv_playlist){
    if (arv_playlist != NULL){
        char playlist[50];
        printf("--- ADICIONAR MUSICA NA PLAYLIST ---\n\nDigite o titulo da playlist: ");
        scanf(" %49[^\n]",playlist);
        ARV_PLAYLIST *buscar_playlist=buscarPlayList(arv_playlist,playlist);
        if (buscar_playlist){
            char musica[TAMANHO];
            char album[TAMANHO]; 
            char artista[TAMANHO];
            printf("\nDigite o titulo da musica: ");
            scanf(" %49[^\n]",musica);
            printf("\nDigite o titulo da album: ");
            scanf(" %49[^\n]",album);
            printf("\nDigite o titulo da artista: ");
            scanf(" %49[^\n]",artista);
            inserirMusicaPlayList(arv_artista,buscar_playlist,artista,album,musica);
        } 
    }  
}
// XIV
void imprimir_playlist(ARV_PLAYLIST *arv_playlist){
        imprimirPlayList(arv_playlist);
}
// XV
void remover_musicaPl(ARV_PLAYLIST *arv_playlist){
    if (arv_playlist){
        char titulo[TAMANHO];
        printf("\n--- REMOVER MUSICA PLAYLLIST ---\nDigite o titulo da PlayList: ");
        scanf(" %49[^\n]",titulo);
        ARV_PLAYLIST *buscar_playlist = buscarPlayList(arv_playlist,titulo);
        if(buscar_playlist){
            MUSICAPL *musicaPL = (MUSICAPL*)malloc(sizeof(MUSICAPL));
            printf("\nDigite o titulo da musica: ");
            scanf(" %49[^\n]",musicaPL->musica);
            printf("\nDigite o titulo da album: ");
            scanf(" %49[^\n]",musicaPL->album);
            printf("\nDigite o titulo da artista: ");
            scanf(" %49[^\n]",musicaPL->artista);
            int retorno = removerMusicaPL(&buscar_playlist->playlist->musicaPL,musicaPL);
            if(retorno) printf("\n\nMusica %s removida com sucesso!",musicaPL->musica);
            else printf("\n\nMusica %s nao encontrada",musicaPL->musica);   
        }else{
            printf("\n\nPlaylist nao encontrada");
        }
    }else{
        printf("\n\nPlaylist esta vazia");
    }
}
// XVI
void remover_playlist(ARV_PLAYLIST *arv_playlist){
    if (arv_playlist){
        char titulo[TAMANHO];
        printf("\n--- REMOVER PLAYLLIST ---\nDigite o titulo da Playlist: ");
        scanf(" %49[^\n]",titulo);
        int retorno = removerPlayList(&arv_playlist,titulo);
        if (retorno)printf("\n\nPlayList %s removida com sucesso!",titulo);
        else printf("\n\nPlayList %s nao encontrada",titulo);   
    }
}
void remover_musica(ARV_ARTISTA *arv_artista,ARV_PLAYLIST *arv_playlist){
    if (arv_artista){
        MUSICAPL *musicaPL = (MUSICAPL*)malloc(sizeof(MUSICAPL));
        printf("\n--- REMOVER MUSICA DE ALBUM ---\nDigite o titulo da musica: ");
        scanf(" %49[^\n]",musicaPL->musica);
        printf("\nDigite o titulo da album: ");
        scanf(" %49[^\n]",musicaPL->album);
        printf("\nDigite o titulo da artista: ");
        scanf(" %49[^\n]",musicaPL->artista);
        encontraRemoveMusica(arv_artista,arv_playlist,musicaPL);
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    }  
}
void menu(){
    printf("\n\n--- ADICIONAR ---\n[1] - Artista\n[2] - Album\n[3] - Musica\n[4] - PlayList\n[5] - Musica PlayList\n");
    printf("\n--- IMPRIMIR ---\n[6] - Artista\n[7] - Album\n[8] - Musica\n[9] - Artista Tipo\n[10] - Artista Estilo\n[11] - Artista Tipo Estilo\n[12] - Todos os Album Ano\n[13] PlayList\n");
    printf("\n--- REMOVER ---\n[14] - Remover musica PlayList\n[15] - Remover PlayList\n[16] - Remover Musica\n");
}
int main(){
    system("cls");
    ARV_ARTISTA *arv_artista = NULL;
    ARV_PLAYLIST *arv_playlist=NULL;
    int op;
    while (1){
        menu();
        scanf("%d",&op); 
        switch (op){
            case 1:
                printf("\n\n");
                adicionar_artista(&arv_artista);
                printf("\n\n");
                break;      
            case 2:
                printf("\n\n");
                adicionar_albuns(arv_artista);
                printf("\n\n");
                break;     
            case 3:
                printf("\n\n");
                adicionar_musica(arv_artista);
                printf("\n\n");
                break;
            case 4:
                printf("\n\n");
                adicionar_playList(&arv_playlist);
                printf("\n\n");
                break;
            case 5:
                printf("\n\n");
                adicionar_musica_playlist(arv_artista,arv_playlist);
                printf("\n\n");
                break;
            case 6:
                printf("\n\n");
                imprimir_artista(arv_artista);
                printf("\n\n");
                break;
            case 7:
                printf("\n\n");
                imprimir_albuns(arv_artista);
                printf("\n\n");
                break;
            case 8:
                printf("\n\n");
                imprimir_musica(arv_artista);
                printf("\n\n");
                break;
            case 9:
                printf("\n\n");
                imp_art_tipo(arv_artista);
                printf("\n\n");
                break;
            case 10:
                printf("\n\n");
                imp_art_estilo(arv_artista);
                printf("\n\n");
                break;
            case 11:
                printf("\n\n");
                imp_art_tipo_estilo(arv_artista);
                printf("\n\n");
                break;
            case 12:
                printf("\n\n");
                imp_album_ano_(arv_artista);
                printf("\n\n");
                break;
            case 13:
                printf("\n\n");
                imprimir_playlist(arv_playlist);
                printf("\n\n");
                break;
            case 14:
                printf("\n\n");
                remover_musicaPl(arv_playlist);
                printf("\n\n");
                break;
            case 15:
                printf("\n\n");
                remover_playlist(arv_playlist);
                printf("\n\n");
                break;
            case 16:
                printf("\n\n");
                remover_musica(arv_artista,arv_playlist);
                printf("\n\n");
                break;
            default:
                printf("Opcao Invalida\n");
                break;
        }
    }
    return 0;
}