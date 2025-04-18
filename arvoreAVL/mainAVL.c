#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvoreAVL.h"
#define TAMANHO 50
// I
void adicionar_artista(ARV_ARTISTA **arv_artista){
    FILE *fptr = fopen("artista.txt","r");
    if(fptr != NULL){
        char palavra[150];
        while (fgets(palavra,sizeof(palavra),fptr)){
            char *separador = strtok(palavra,"|");
            ARTISTA *artista=(ARTISTA*)malloc(sizeof(ARTISTA));
            if(separador){
                strcpy(artista->nome,separador);
                separador = strtok(NULL,"|");
            }if (separador){
                strcpy(artista->tipo,separador);
                separador = strtok(NULL,"|");
            }if (separador){
                strcpy(artista->estilo,separador);
            }
            artista->albuns=NULL; 
            artista->quant_albuns = 0;    
            int retorno = inserirArtista(arv_artista,artista);
            if (retorno) printf("\n\nArtista %s inserido com sucesso!",artista->nome);
            else printf("\n\nArtista %s ja existe",artista->nome);
        }
        fclose(fptr);
    }
}
// II
void adicionar_albuns(ARV_ARTISTA *arv_artista){
    FILE *fptr = fopen("album.txt","r");
    if(fptr != NULL){
        char palavra[150];
        char artista[TAMANHO];
        while (fgets(palavra,sizeof(palavra),fptr)){
            char *separador = strtok(palavra,"|");
            ALBUNS *album=(ALBUNS*)malloc(sizeof(ALBUNS));
            if(separador){
                strcpy(artista,separador);
                separador = strtok(NULL,"|");
            }
            if(separador){
                strcpy(album->titulo,separador);
                separador = strtok(NULL,"|");
            }if (separador){
                int valor = atoi(separador);
                album->ano_lancamento=valor;
                separador = strtok(NULL,"|");
            }
            album->musicas = NULL;
            album->quant_musica = 0;    
            int retorno = adicionarAlbum(arv_artista,artista,album);
            if (retorno) printf("\n\nArtista %s inserido com sucesso!",album->titulo);
            else printf("\n\nArtista %s ja existe",album->titulo);
        }
        fclose(fptr);
    }
}
// III
void adicionar_musica(ARV_ARTISTA *arv_artista){
    FILE *fptr = fopen("musica.txt","r");
    if(fptr != NULL){
        char palavra[150];
        char artista[TAMANHO];
        char album[TAMANHO];
        while (fgets(palavra,sizeof(palavra),fptr)){
            char *separador = strtok(palavra,"|");
            MUSICA *musica=(MUSICA*)malloc(sizeof(MUSICA));
            if(separador){
                strcpy(artista,separador);
                separador = strtok(NULL,"|");
            }
            if(separador){
                strcpy(album,separador);
                separador = strtok(NULL,"|");
            if (separador){
                strcpy(musica->titulo,separador);
                separador = strtok(NULL,"|");
            }
            }if (separador){
                float valor = atoi(separador);
                musica->quant_munitos=valor;
                separador = strtok(NULL,"|");
            }   
            int retorno = adicionarMusica(arv_artista,artista,album);
            if (retorno) printf("\n\nArtista %s inserido com sucesso!",musica->titulo);
            else printf("\n\nArtista %s ja existe",musica->titulo);
        }
        fclose(fptr);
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
void imprimir_playlist(ARV_PLAYLIST *arv_playlist){
        imprimirPlayList(arv_playlist);
}
int main(){
        system("cls");
        ARV_ARTISTA *arv_artista = NULL;

        adicionar_artista(&arv_artista);
        printf("\nALBUM\n");
        adicionar_albuns(arv_artista);

        ARV_PLAYLIST *arv_playlist=NULL;

        int op;
        while (1){
            printf("[1] - Adicionar\n[2] - Imprimir\n[0] - Sair\n");
            scanf("%d",&op);
            switch (op){
            case 1:
                printf("\n\n--- ADICIONAR ---\n[1] - Artista\n[2] - Album\n[3] - Musica\n[4] - PlayList\n[5] - Musica PlayList\n");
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
                    default:
                        printf("Opcao Invalida\n");
                        break;
                }
                break;
            case 2:
                printf("\n\n--- IMPRIMIR ---\n[1] - Artista\n[2] - Album\n[3] - Musica\n[4] - Artista Tipo\n[5] - Artista Estilo\n[6] - Artista Tipo Estilo\n[8] - Todos os Album Ano\n[9] PlayList\n");
                scanf("%d",&op);
                switch (op){
                    case 1:
                        printf("\n\n");
                        imprimir_artista(arv_artista);
                        printf("\n\n");
                        break;
                    case 2:
                        printf("\n\n");
                        imprimir_albuns(arv_artista);
                        printf("\n\n");
                        break;
                    case 3:
                        printf("\n\n");
                        imprimir_musica(arv_artista);
                        printf("\n\n");
                        break;
                    case 4:
                        printf("\n\n");
                        imp_art_tipo(arv_artista);
                        printf("\n\n");
                        break;
                    case 5:
                        printf("\n\n");
                        imp_art_estilo(arv_artista);
                        printf("\n\n");
                        break;
                    case 6:
                        printf("\n\n");
                        imp_art_tipo_estilo(arv_artista);
                        printf("\n\n");
                        break;
                    case 7:
                        printf("\n\n");
                        imp_album_ano_(arv_artista);
                        printf("\n\n");
                        break;
                    case 8:
                        printf("\n\n");
                        imprimir_playlist(arv_playlist);
                        printf("\n\n");
                        break;
                    default:
                        printf("Opcao Invalida\n");
                        break;
                }
                break;
            default:
                printf("Opcao Invalida\n");
                break;
            }
        }
    return 0;
}