#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvores.h"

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
            printf("1 - Adicionar Artista\n2 - Imprimir Artista\n0 - Sair\n");
            scanf("%d",&op);
            switch (op){
            case 1:
                adicionar_artista(&arv_artista);
                break;
            case 2:
                imprimir_artista(arv_artista);
                break;
            default:
                printf("Opcao Invalida\n");
                break;
            }
        }
    return 0;
}