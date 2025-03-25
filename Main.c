#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvores.h"

// I
void adicionar_artista(ARV_ARTISTA **arv_artista){
    printf("\n\n");
    ARTISTA *artista=(ARTISTA*)malloc(sizeof(ARTISTA));  
    printf("---CADASTRAR ARTISTA---\nNome do Artista: ");
    scanf(" %49[^\n]",artista->nome);
    printf("Tipo: ");
    scanf(" %49[^\n]",artista->tipo);
    printf("Estilo Musical: ");
    scanf(" %49[^\n]",artista->estilo);
    artista->quant_albuns=0;
    artista->albuns=NULL;
    inserirArtista(arv_artista,artista);
    printf("\n\n");
}
// II
void adicionar_albuns(ARV_ARTISTA *arv_artista){
    printf("\n\n");
    char string[50];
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
        inserirAlbuns(&busca_artista->artista->albuns,albuns);
        busca_artista->artista->quant_albuns+=1;
        printf("\n\n");
    }else{
        printf("\nArtista nao encontrado\n\n");
    }
}
// III
void adicionar_musica(ARV_ARTISTA *arv_artista){
    printf("\n\n");
    MUSICA *musica=(MUSICA*)malloc(sizeof(MUSICA));  
    char string[50];
    printf("--- ADICIONAR MUSICA ---\n\nNome do Artista: ");
    scanf("%s",string);
    ARV_ARTISTA *buscar_artista=buscarArtista(arv_artista,string);
    if (buscar_artista){
        printf("Nome do Album: ");
        scanf("%s",string);
        ARV_ALBUNS *buscar_albuns=buscarAlbum(buscar_artista->artista->albuns,string);
        if(buscar_albuns){
            printf("\n--- DIGITE AS INFORMACOES DA MUSICA ---\n\nTitulo do musica: ");
            scanf("%s",musica->titulo);
            printf("Minutos: ");
            scanf("%f",&musica->quant_munitos);
            inserirMusica(&buscar_albuns->albuns->musicas,musica);
            buscar_albuns->albuns->quant_musica+=1;
            printf("\n\n");
        }else{
            printf("\n\nAlbum nao encontrada\n\n");
        }
    }else{
        printf("\n\nArtista nao encontrado\n\n");
    } 
}
// IV
void imprimir_artista(ARV_ARTISTA *arv_artista){
    printf("\n\n");
    if(arv_artista != NULL){
        printf("--- ARTISTAS ---\n\n");
        imprimirArtista(arv_artista);
        printf("\n\n");
    }else{
        printf("\n\nNenhum Artista Cadastrado\n\n");
    }
}
// V
void imp_art_tipo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char tipo[50];
        printf("Tipo: ");
        scanf("%s",tipo);
        printf("--- ARTISTAS ---\n\n");
        impArtistaTipo(arv_artista,tipo);
        printf("\n\n");
    }else{
        printf("\n\nNenhum Artista Cadastrado\n\n");
    } 
}
// VI
void imp_art_estilo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char estilo[50];
        printf("Estilo: ");
        scanf("%s",estilo);
        printf("--- ARTISTAS ---\n\n");
        impArtistaEstilo(arv_artista,estilo);
        printf("\n\n");
    }else{
        printf("\n\nNenhum Artista Cadastrado\n\n");
    } 
}
// VII
void  imp_art_tipo_estilo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char tipo[50]; 
        char estilo[50];

        printf("Tipo: ");
        scanf("%s",tipo);
        printf("Estilo: ");
        scanf("%s",estilo);

        impArtistaTipoEstilo(arv_artista,tipo,estilo);
        printf("\n\n");
    }else{
        printf("\n\nNenhum Artista Cadastrado\n\n");
    } 
}
// VIII
void imprimir_albuns(ARV_ARTISTA *arv_artista){
    printf("\n\n");
    char string[50];
    printf("---BUSCAR ALBUNS---\nNome do artista: ");
    scanf(" %49[^\n]",string);
    ARV_ARTISTA *busca_artista = buscarArtista(arv_artista,string);
    if (busca_artista){
        printf("\n\n--- ALBUNS ---\n");
        imprimirAlbuns(busca_artista->artista->albuns);
        printf("\n\n");
    }else{
        printf("\nArtista nao encontrado\n\n");
    }
}

// X
void imprimir_musica(ARV_ARTISTA *arv_artista){ 
    printf("\n\n");
    char string[50];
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
            printf("\n\n");
        }else{
            printf("\n\nAlbum nao encontrada\n\n");
        }
    }else{
        printf("\n\nArtista nao encontrado\n\n");
    }
}
// XI
void imp_album_ano_(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        int ano;
        scanf("%d",&ano);
        impAlbumAnoTodos(arv_artista,&ano);
        printf("\n\n");
    }else{
        printf("\n\nArtista nao encontrado\n\n");
    }
}

int main(){
        system("cls");
        ARV_ARTISTA *arv_artista=NULL;

        int op;
        while (1){
            printf("[1] - Adicionar\n[2] - Imprimir\n[0] - Sair\n");
            scanf("%d",&op);
            switch (op){
            case 1:
                printf("\n\n--- ADICIONAR ---\n[1] - Artista\n[2] - Album\n[3] - Musica\n");
                scanf("%d",&op);
                switch (op){
                    case 1:
                        adicionar_artista(&arv_artista);
                        break;
                    case 2:
                        adicionar_albuns(arv_artista);
                        break;
                    case 3:
                        adicionar_musica(arv_artista);
                        break;
                    default:
                        printf("Opcao Invalida\n");
                        break;
                }
                break;
            case 2:
                printf("\n\n--- IMPRIMIR ---\n[1] - Artista\n[2] - Album\n[3] - Musica\n[4] - Artista Tipo\n[5] - Artista Estilo\n[6] - Artista Tipo Estilo\n[8] - Todos os Album Ano\n");
                scanf("%d",&op);
                switch (op){
                    case 1:
                        imprimir_artista(arv_artista);
                        break;
                    case 2:
                        imprimir_albuns(arv_artista);
                        break;
                    case 3:
                        imprimir_musica(arv_artista);
                        break;
                    case 4:
                        imp_art_tipo(arv_artista);
                        break;
                    case 5:
                        imp_art_estilo(arv_artista);
                        break;
                    case 6:
                        imp_art_tipo_estilo(arv_artista);
                        break;
                    case 7:
                        imp_album_ano_(arv_artista);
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