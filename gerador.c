#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

# define QUANTIDADE 10000

typedef struct No {
    char linha[100];
    struct No *esq, *dir;
} No;

void escrever_artista(){    
    FILE *artista = fopen("artista.txt", "w");
    if (artista == NULL) {
        printf("Erro ao abrir artista 'W'");
        return;
    }
    char str[30];
    char tipo[4][10] = {"cantor", "Dupla", "Banda", "Grupo"};
    char estilo[9][15] = {"Samba", "Sertanejo", "Pagode", "Hip Hop", "Pop", "Rock", "Reggae", "Jazz", "Forro"};
    int i,j,cont1 = 0; 
    
    for (i = 0; i < QUANTIDADE; i++){
        int cont=0;
        int sorteio = rand()%(10-5+1)+5;
        for (j= 0; j < sorteio; j++){
            str[cont++]=rand()%(122-97+1)+97;
        }
        str[cont]=124;
        cont++;
        int j=0;
        int r = rand()%4;
        while(tipo[r][j] != '\0'){
            str[cont++]=tipo[r][j++];
        }
        str[cont]=124;
        cont++;
        r = rand()%9;
        j=0;
        while(estilo[r][j] != '\0'){
            str[cont++]=estilo[r][j++];
        }
        str[cont++]='\0';
        fprintf(artista,"%s\n",str);
        cont1++;
        printf("%s\n",str);
    }
    printf("%d Artistas Inserido\n\n",cont1);

    fclose(artista);

}

void escrever_album(){
    FILE *artista = fopen("artista.txt","r");
    if (artista == NULL) {
        printf("Erro ao abrir artista 'R'");
        return;
    }
    FILE *album = fopen("album.txt","w");
    if (album == NULL) {
        printf("Erro ao abrir album 'W'");
        return;
    }

    char palavra[50];
    int j,cont1=0,cont2=0;
    while (fgets(palavra,sizeof(palavra),artista)){
        int quantade_album=20;
        quantade_album ++;
        while (--quantade_album){
            char str[50];
            int cont = 0;
            int i = 0;
            while(palavra[i] != '|'){
                str[cont++]=palavra[i++];
            }
            str[cont]=124;
            cont++;
            int sorteio = rand() % (5 - 3 + 1) + 3;
            for (j = 0; j < sorteio; j++) {
                str[cont++] = rand() % (122 - 97 + 1) + 97; 
            }
            str[cont]=124;
            cont++;
            char ano[4];
            sorteio=rand()%(2025-2000+1)+2000;
            sprintf(ano, "%d", sorteio);
            i=0;
            while (ano[i] != '\0'){
                str[cont++]=ano[i++];
            }
            str[cont]='\0';
            fprintf(album,"%s\n",str);
            cont2++;
        }
        cont1 ++;
    }
    printf("%d Artista Lido\n",cont1);
    printf("%d Album Inserido\n\n",cont2);
    fclose(artista);
    fclose(album);
}
void escrever_musica(){
    FILE *album = fopen("album.txt","r");
    if (album == NULL) {
        printf("Erro ao abrir album 'R'");
        return;
    }
    FILE *musica = fopen("musica.txt","w");
    if (musica == NULL) {
        printf("Erro ao abrir musica 'W'");
        return;
    }

    char palavra[50];
    char str[50];
    int j,cont1 = 0,cont2 = 0;
    while (fgets(palavra,sizeof(palavra),album)){
        int i; 
        strcpy(str, "");
        char *separador = strtok(palavra, "|");
        if (separador) {
            strcat(str, separador);  
            separador = strtok(NULL, "|");
        }
        if(separador){
            strcat(str,"|");
            strcat(str, separador);
        }
        strcat(str,"|");
        int tamanho = strlen(str);
        for (i = 0; i<10; i++){
            int t=tamanho;
            int sorteio = rand() % (5 - 3 + 1) + 3;
            for (j = 0; j < sorteio; j++) {
                str[t++] = rand() % (122 - 97 + 1) + 97; 
            }
            str[t++]=124;
            sorteio = rand() %(53 - 49 + 1) + 49;
            str[t++]=sorteio;
            str[t++]=46;
            sorteio = rand() %(53 - 49 + 1) + 49;
            str[t++]=sorteio;

            sorteio = rand() %(57 - 48 + 1) + 48;
            str[t++]=sorteio;

            str[t]='\0';
            fprintf(musica,"%s\n",str);
           cont2 ++;
        //    printf("%s\n",str);
        }
        cont1++;
    }
    printf("%d Album Lido\n",cont1);
    printf("%d Musica Inserida\n\n",cont2);


    fclose(album);
    fclose(musica);
}

No* novoNo(char *linha) {
    No *no = (No *)malloc(sizeof(No));
    strcpy(no->linha,linha);  
    no->esq = no->dir = NULL;
    return no;
}

int verificaInsercao(const char *linhaArvore, const char *linhaNova) {
    char copia1[100], copia2[100];
    strcpy(copia1, linhaArvore);
    strcpy(copia2, linhaNova);
    
    char *ptr1 = strtok(copia1, "|");
    char *ptr2 = strtok(copia2, "|");
    
    return strcmp(ptr2, ptr1);
}

int inserir(No **raiz, char *linha) {
    int inserio = 1;
    if (*raiz == NULL) {
        *raiz = novoNo(linha);
    }
    else if (verificaInsercao((*raiz)->linha, linha) < 0) {
        inserir(&(*raiz)->esq, linha);
    }else if(verificaInsercao((*raiz)->linha, linha) > 0){
        inserir(&(*raiz)->dir, linha);
    }else{
        inserio = 0;
    }
    return inserio;
}

void imprimirInserso(No *raiz, FILE *saida) {
    
    if(raiz != NULL){
        imprimirInserso(raiz->esq,saida);
        fprintf(saida,"%s",raiz->linha);
        imprimirInserso(raiz->dir,saida);
    }
}
void imprimirOrdem(No *raiz, FILE *saida) {   
    if(raiz != NULL){
        
        imprimirOrdem(raiz->dir,saida);
        fprintf(saida,"%s",raiz->linha);
        imprimirOrdem(raiz->esq,saida);    
    }
}
void liberarArvore(No *raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        free(raiz->linha);
        free(raiz);
    }
}
void ordenar(){
    FILE *artista = fopen("artista.txt", "r");
    if (artista == NULL) {
        perror("Erro ao abrir artista.txt");
        return;
    }
    char palavra[100];
    No *raiz=NULL;
    int cont=0;
    while (fgets(palavra, sizeof(palavra),artista)) {
        int r = inserir(&raiz, palavra);
        if(r == 0 || r == -1)cont++;
    }
    fclose(artista);

    FILE *artistaOrdCresente = fopen("output/artistaOrdenadoCresente.txt", "w");
    if (artistaOrdCresente == NULL) {
        printf("Erro ao abrir artistaOrdCresente.txt");
        return;
    }
    FILE *artistaOrdDecersente = fopen("output/artistaOrdenadoDecresente.txt", "w");
    if (artistaOrdDecersente == NULL) {
        printf("Erro ao abrir artistaOrdDecresente.txt");
        return;
    }

    imprimirOrdem(raiz,artistaOrdCresente);
    imprimirInserso(raiz,artistaOrdDecersente);
    printf("\n\nArtista repedidos: %d\n\n",cont);
    fclose(artistaOrdCresente);
    fclose(artistaOrdDecersente);
    liberarArvore(raiz);
}
int main() {
    srand(time(NULL));
    escrever_artista();
    escrever_album();
    escrever_musica();
    ordenar();
    return 0;
}