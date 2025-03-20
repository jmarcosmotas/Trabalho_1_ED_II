#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvores.h"

void adicionar_musica(ARV_ARTISTA *arv_artista){
    MUSICA musica;  
    char string[50];
    printf("--- ADICIONAR MUSICA ---\n\nNome do Artista: ");
    scanf("%s",string);
    ARV_ARTISTA *buscar_artista=buscarArtista(arv_artista,string);
    if (buscar_artista){
        printf("Nome do Album: ");
        scanf("%s",string);
        ARV_ALBUNS *buscar_albuns=buscarAlbum(buscar_artista->artista.albuns,string);
        if(buscar_albuns){
            printf("\n--- DIGITE AS INFORMACOES DA MUSICA ---\n\nTitulo do Musica: ");
            scanf("%s",musica.titulo);
            printf("Minutos: ");
            scanf("%f",&musica.quant_munitos);
            inserirMusica(&buscar_albuns->albuns.musicas,&musica);
            buscar_albuns->albuns.quant_musica+=1;
            printf("\n\n");
        }else{
            printf("\n\nAlbum nao encontrada\n");
        }
    }else{
        printf("\n\nArtista nao encontrado\n");
    }
    
}
void adicionar_albuns(ARV_ARTISTA *arv_artista){
    system("cls");
    char string[50];
    ALBUNS albuns; 
    printf("--- CADASTRAR ALBUNS ---\nBuscar artista\nNome do artista: ");
    scanf(" %49[^\n]",string);
    ARV_ARTISTA *busca_artista = buscarArtista(arv_artista,string);
    if (busca_artista){
        printf("\n--- DIGITE AS INFORMACOES DO ALBUM ---\n\nTitulo do album: ");
        scanf(" %49[^\n]",albuns.titulo);
        printf("Ana de Lancamento: ");
        scanf(" %d",&albuns.ano_lancamento);
        albuns.quant_musica=0;       
        inserirAlbuns(&busca_artista->artista.albuns,&albuns);
        busca_artista->artista.quant_albuns+=1;
        printf("\n\n");
    }else{
        printf("\nArtista nao encontrado\n\n");
    }
}
void adicionar_artista(ARV_ARTISTA **arv_artista){
    system("cls");

    ARTISTA artisista;

    printf("---CADASTRAR ARTISTA---\nNome do Artista: ");
    scanf(" %49[^\n]",artisista.nome);
    printf("Tipo: ");
    scanf(" %49[^\n]",artisista.tipo);
    printf("Estilo Musical: ");
    scanf(" %49[^\n]",artisista.estilo);
    artisista.quant_albuns=0;

    int retorno=inserirArtista(arv_artista,&artisista);

    if(retorno == 1) printf("Artista cadastrado com sucesso!\n\n");
    else if(retorno == -1) printf("Artista ja existente.\n\n");  
    else printf("Erro ao cadastrar artista.\n\n");
}
void imprimir_musica(ARV_ARTISTA *arv_artista){  
    char string[50];
    printf("---BUSCAR ALBUNS---\nNome do artista: ");
    scanf(" %49[^\n]",string);
    ARV_ARTISTA *buscar_artista = buscarArtista(arv_artista,string);
    if (buscar_artista){
        printf("Nome do Album: ");
        scanf("%s",string);
        ARV_ALBUNS *buscar_albuns=buscarAlbum(buscar_artista->artista.albuns,string);
        if(buscar_albuns){
            printf("\n\n--- MUSICAS ---\n");
            imprimirMusica(buscar_albuns->albuns.musicas);
            printf("\n\n");
        }else{
            printf("\n\nAlbum nao encontrada\n");
        }
    }else{
        printf("\n\nArtista nao encontrado\n\n");
    }
}
void imprimir_albuns(ARV_ARTISTA *arv_artista){
    system("cls");
    char string[50];
    printf("---BUSCAR ALBUNS---\nNome do artista: ");
    scanf(" %49[^\n]",string);
    ARV_ARTISTA *busca_artista = buscarArtista(arv_artista,string);
    if (busca_artista){
        printf("\n\n--- ALBUNS ---\n");
        imprimirAlbuns(busca_artista->artista.albuns);
        printf("\n\n");
    }else{
        printf("\n\nArtista nao encontrado\n\n");
    }
}
void imprimir_artista(ARV_ARTISTA *arv_artista){
    system("cls");
    printf("--- ARTISTAS ---\n\n");
    imprimirArtista(arv_artista);
    printf("\n\n");
}

int main(){
        ARV_ARTISTA *arv_artista=NULL;

        int op;
        while (1){
            printf("[1] - Adicionar Artista\n[2] - Imprimir Artistas\n[3] - Adicionar Album\n[4] - Imprimir Albuns\n[5] - Adicionar Musica\n[6] - Imprimir Musica\n[0] - Sair\n");

            scanf("%d",&op);
            switch (op){
            case 1:
                adicionar_artista(&arv_artista);
                break;
            case 2:
                imprimir_artista(arv_artista);
                break;
            case 3:
                adicionar_albuns(arv_artista);
                break;
            case 4:
                imprimir_albuns(arv_artista);
                break;
            case 5:
                adicionar_musica(arv_artista);
                break;
            case 6:
                imprimir_musica(arv_artista);
            default:
                printf("Opcao Invalida\n");
                break;
            }
        }
    return 0;
}