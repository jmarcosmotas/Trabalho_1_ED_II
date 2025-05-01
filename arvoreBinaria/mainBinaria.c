#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "arvoreBinaria.h"
#define TAM_PALAVRA 100

// I 
void _InserirArtTeclado(ARV_ARTISTA **arv_artista){
    ARTISTA *artista=(ARTISTA*)malloc(sizeof(ARTISTA));
    if(artista){
        printf("---ADICIONAR ARTISTA---\nNome do Artista: ");
        scanf(" %49[^\n]",artista->nome);
        printf("Tipo: ");
        scanf(" %49[^\n]",artista->tipo);
        printf("Estilo Musical: ");
        scanf(" %49[^\n]",artista->estilo);
        artista->quant_albuns=0;    
        artista->albuns=NULL;   

        int retorno = inserirArtista(arv_artista,artista);
        if (retorno == 1) 
            printf("\n\nArtista %s inserido com sucesso!\n",artista->nome);
        else if(retorno == 0)
            printf("\n\nArtista %s ja existe\n",artista->nome);
        else if(retorno == -1)
            printf("\n\nERRO ao alocar menoria\n");
    }
    else{
        printf("ERRO ao alocar menoria\n");
    }
}
// double
void _InserirArtArquivo(ARV_ARTISTA **arv_artista){
    FILE *fptr = fopen("C:/Users/JMarcos/OneDrive/Estudo/ESTRUTURAS DE DADOS II/1_Trabalho_de_ED_II/output/artista.txt","r");
    // double tempo;
    if(fptr != NULL){
        char palavra[TAM_PALAVRA];
        // LARGE_INTEGER inicio, fim, freq;
        // QueryPerformanceFrequency(&freq);
        // QueryPerformanceCounter(&inicio);
        while (fgets(palavra,sizeof(palavra),fptr)){
            palavra[strcspn(palavra, "\n")] = '\0';
            char *separador = strtok(palavra,"|");
            ARTISTA *artista=(ARTISTA*)malloc(sizeof(ARTISTA));
            if(artista){
                if(separador){
                    strcpy(artista->nome,separador);
                    separador = strtok(NULL,"|");
                }if (separador){
                    strcpy(artista->tipo,separador);
                    separador = strtok(NULL,"|");
                }if (separador){
                    
                    strcpy(artista->estilo,separador);
                    separador = strtok(NULL,"|");
                }
                artista->albuns=NULL; 
                artista->quant_albuns = 0;   
                int retorno = inserirArtista(arv_artista,artista);
                if (retorno == 1) 
                    printf("Artista %s inserido com sucesso!\n",artista->nome);
                else if(retorno == 0)
                    printf("Artista %s ja existe\n",artista->nome);
                else if(retorno == -1)
                    printf("ERRO ao alocar menoria\n");
            }
            else{
                printf("ERRO ao alocar menoria\n");
            }
        }
        // QueryPerformanceCounter(&fim);
        // tempo = (double)(fim.QuadPart - inicio.QuadPart) / freq.QuadPart;
        // printf("%.6f\n",tempo * 1000);
        fclose(fptr);        
    }else{
        printf("\n\nERRO ao abrir o arquivo de Artista!\n");
    }
    // return tempo * 1000;
}

// II
void _InserirAlbTecaldo(ARV_ARTISTA *arv_artista){
    ALBUNS *album=(ALBUNS*)malloc(sizeof(ALBUNS)); 
    if (album){
        printf("---ADICIONAR ALBUNS PARA UM ARTISTA----\nNome do artista: ");
        char artista[TAMANHO];
        scanf(" %49[^\n]",artista);
        printf("\n---INFORMACOES DO ALBUM---\nTitulo do album: ");
        scanf(" %49[^\n]",album->titulo);
        printf("Ano de Lancamento: ");
        scanf(" %d",&album->ano_lancamento);
        album->quant_musica=0;    
        album->musicas=NULL;
        int retorno = adicionarAlbum(arv_artista,artista,album);
        if (retorno == 1) 
            printf("\n\nAlbum %s inserido com sucesso!\n",album->titulo);
        else if (retorno == 0)
            printf("\n\nAlbum %s ja existe\n",album->titulo);
        else if (retorno == -1)
            printf("\n\nERRO ao alocar menoria\n");
        else if(retorno == -2)
            printf("\n\nArtista %s nao encontrada\n",artista);  
    }else{
        printf("ERRO ao abrir o arquivo de Album!\n");
    }
                
}
void _InserirAlbArquivo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        FILE *fptr = fopen("C:/Users/JMarcos/OneDrive/Estudo/ESTRUTURAS DE DADOS II/1_Trabalho_de_ED_II/output/album.txt","r");
        if(fptr != NULL){
            char palavra[TAM_PALAVRA];
            char artista[TAMANHO];
            while (fgets(palavra,sizeof(palavra),fptr)){
                palavra[strcspn(palavra, "\n")] = '\0';
                char *separador = strtok(palavra,"|");
                ALBUNS *album=(ALBUNS*)malloc(sizeof(ALBUNS));
                if(album){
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
                    if (retorno == 1){
                        printf("Album %s inserido com sucesso!\n",album->titulo);
                    }else if (retorno == 0)
                        printf("Album %s ja existe\n",album->titulo);
                    else if (retorno == -1)
                        printf("ERRO ao alocar menoria\n");
                    else if(retorno == -2)
                        printf("Artista %s nao encontrada\n",artista);
                }else{
                    printf("ERRO ao alocar menoria\n");
                }
            }
            fclose(fptr);
        }else{
            printf("ERRO ao abrir o arquivo de Album!\n");
        }
    }else{
        printf("Nenhum artista cadastrado\n");
    }
}
// III
void _InserirMuscTeclado(ARV_ARTISTA *arv_artista){
    if (arv_artista){
        MUSICA *musica=(MUSICA*)malloc(sizeof(MUSICA));
        if(musica){
            char artista[TAMANHO];
            char album[TAMANHO];
            printf("---ADICIONAR MUSICA PARA UM ALBUM ---\nNome do artista: ");
            scanf(" %49[^\n]",artista);
            printf("Titulo do album: ");
            scanf(" %49[^\n]",album);
            printf("\n---INFORMACOES DA MUSICA---\nTitulo da musica: ");
            scanf(" %49[^\n]",musica->titulo);
            printf("Quantidade de minutos: ");
            scanf("%f",&musica->quant_munitos);

            int retorno = adicionarMusica(arv_artista,artista,album,musica);
            if (retorno == 1) 
                printf("\n\nMusica %s inserido com sucesso!\n",artista);
            else if (retorno == 0)
                printf("\n\nMusica %s ja existe\n",musica->titulo);
            else if (retorno == -1)
                printf("\n\nERRO ao alocar menoria\n");
            else if(retorno == -2)
                printf("\n\nAlbum %s nao encontrada\n",album);
            else if (retorno == -3)
                printf("\n\nArtista %s nao encontrada\n",artista);
        }else{
            printf("ERRO ao abrir o arquivo de musica!\n");
        }
    }else{
        printf("Nenhum artista cadastrado\n");
    }
}
void _InserirMuscArquivo(ARV_ARTISTA *arv_artista){
    if(arv_artista){
        FILE *fptr = fopen("C:/Users/JMarcos/OneDrive/Estudo/ESTRUTURAS DE DADOS II/1_Trabalho_de_ED_II/output/musica.txt","r");
        if(fptr != NULL){
            char palavra[TAM_PALAVRA];
            char artista[TAMANHO];
            char album[TAMANHO];
            while (fgets(palavra,sizeof(palavra),fptr)){
                palavra[strcspn(palavra, "\n")] = '\0';
                char *separador = strtok(palavra,"|");
                MUSICA *musica=(MUSICA*)malloc(sizeof(MUSICA));
                if(musica){
                    if(separador){
                        strcpy(artista,separador);
                        separador = strtok(NULL,"|");
                    }
                    if(separador){
                        strcpy(album,separador);
                        separador = strtok(NULL,"|");
                    }if (separador){
                        strcpy(musica->titulo,separador);
                        separador = strtok(NULL,"|");
                    }
                    if (separador){
                        float valor = atof(separador);
                        musica->quant_munitos=valor;
                    }
                    int retorno = adicionarMusica(arv_artista,artista,album,musica);
                    if (retorno == 1)
                        printf("Musica %s inserido com sucesso!\n",musica->titulo);
                    else if (retorno == 0)
                        printf("Musica %s ja existe\n",musica->titulo);
                    else if (retorno == -1)
                        printf("ERRO ao alocar menoria\n");
                    else if(retorno == -2)
                        printf("Album %s nao encontrada\n",album);
                    else if (retorno == -3)
                        printf("Artista %s nao encontrada\n",artista);
                }else{
                    printf("ERRO ao alocar menoria\n");
                } 
            }
            fclose(fptr);
        }else{
            printf("ERRO ao abrir o arquivo de musica!\n");
        }
    }else{
        printf("Nenhum artista cadastrado\n");
    }
}
// IV
void _ImprimirArtista(ARV_ARTISTA *arv_artista){
    printf("\n\n");
    if(arv_artista != NULL){
        printf("---TODOS OS ARTISTAS CADASTRADO---\n\n");
        imprimirArtista(arv_artista);
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    }
}
// V
void _ImpArtistaTipo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char tipo[TAMANHO];
        printf("---TODOS OS ARTISTA DE UM DETERMINADO TIPO---\nTipo de Artista: ");
        scanf(" %49[^\n]",tipo);
        printf("\n");
        if(impArtistaTipo(arv_artista,tipo)){
            printf("Nenhum artistas do tipo %s\n\n",tipo);
        }
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    } 
}
// VI
void _ImpArtistaEstilo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char estilo[TAMANHO];
        printf("---TODOS OS ARTISTA DE UM DETERMINADO ESTILO---\nEstilo musical: ");
        scanf(" %49[^\n]",estilo);
        printf("\n");
        if(impArtistaEstilo(arv_artista,estilo))
            printf("Nenhum artistas do estilo %s\n\n",estilo);
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    } 
}
// VII
void  _ImpArtistaTipoEstilo(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        char tipo[TAMANHO]; 
        char estilo[TAMANHO];
        printf("---TODOS OS ARTISTA DE UM DETERMINADO TIPO E ESTILO---\nTipo: ");
        scanf(" %49[^\n]",tipo);
        printf("Estilo: ");
        scanf(" %49[^\n]",estilo);
        printf("\n");
        if(impArtistaTipoEstilo(arv_artista,tipo,estilo)){
            printf("Nenhum artistas do tipo %s e estilo %s\n\n",tipo,estilo);
        }
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    } 
}
// VIII
void _ImprimirAlbuns(ARV_ARTISTA *arv_artista){
    if (arv_artista){
        printf("\n\n");
        char nome[TAMANHO];
        printf("---TODOS OS ALBUNS DE UM DETERMINADO ARTISTA---\nNome do artista: ");
        scanf(" %49[^\n]",nome);
        printf("\n");
        if(imprimirAlbuns(arv_artista,nome)){
            printf("\n\nArtista %s nao possui album",nome);
        }
    }
}
// IX
void _ImprimirAlbumAno(ARV_ARTISTA *arv_artista){
    if(arv_artista){
        printf("---TODOS OS ALBUNS DE UM DETERMINADO ANO DE UM ARTISTA---\nNome do Artista: ");
        char nome[TAMANHO];
        int ano;
        scanf(" %49[^\n]",nome);
        printf("Ano: ");
        scanf("%d",&ano);
        printf("\n");
        if(imprimirAlbumAno(arv_artista,nome,&ano)){
            printf("Artista nao encontrado: ");
        } 
    }else{
        printf("\n\nNenhum artista cadastrado");
    }
}
// X
// double
void _ImprimirMusica(ARV_ARTISTA *arv_artista){ 
    // double tempo;
    if (arv_artista){
        char nome[TAMANHO];
        char titulo[TAMANHO];
        printf("--- TODAS AS MUSICAS DE UM DETERMINADO ALBUM ---\nNome do artista: ");
        scanf(" %49[^\n]", nome);
        printf("Titulo do album: ");
        scanf(" %49[^\n]", titulo);
        printf("\n");
        // strcpy(nome,artista);
        // strcpy(titulo,album);
        // LARGE_INTEGER inicio, fim, freq;
        // QueryPerformanceFrequency(&freq);
        // QueryPerformanceCounter(&inicio);
        int retorno = imprimirMusica(arv_artista,nome,titulo);
        // QueryPerformanceCounter(&fim);
        // tempo = (double)(fim.QuadPart - inicio.QuadPart) / freq.QuadPart;
        // if(retorno == 1){  
        //     printf("%.6f\n",tempo * 1000);
        // }
        if(retorno ==0)
            printf("Album nao possui musica: ");
        else if (retorno == -1)
            printf("Album nao encontrado: ");
        else if(retorno == -2)
            printf("Artista nao encontrado: ");   
    }else{
        printf("\n\nNenhum artista cadastrado");
    }
    // return tempo * 1000;
}
// XI
void _ImpAlbumAnoTodos(ARV_ARTISTA *arv_artista){
    if(arv_artista != NULL){
        printf("---TODOS OS ALBUNS DE UM DETERMINADO ANO---\nAno: ");
        int ano;
        scanf("%d",&ano);
        printf("\n");
        if(impAlbumAnoTodos(arv_artista,&ano)){
            printf("Nenhum album do ano %d\n\n",ano);
        }
    }else{
        printf("\n\nNenhum artista cadastrado");
    }
}
// XII
void _DadosMusica(ARV_ARTISTA *avr_artista){
    if (avr_artista){
        char titulo[TAMANHO];
        printf("DADOS DE UMA DETERMINADA MUSICA\nTitulo da Musica: ");
        scanf(" %49[^\n]",titulo);
        printf("\n");
        if(dadosMusica(avr_artista,titulo))
            printf("Nenhuma Musica encontrada com titulo %s",titulo); 
    }else{
        printf("\n\nNenhum artista cadastrado");
    }
}
// XIII
void _InserirPlayList(ARV_PLAYLIST **arv_playlist){
    PLAYLIST *playlist = (PLAYLIST*)malloc(sizeof(PLAYLIST));
    printf("--- ADICIONAR UMA PLAYLIST ---\nTitulo de playlist: ");
    scanf(" %49[^\n]",playlist->titulo);
    playlist->musicaPL=NULL;
    int retorno = inserirPlayList(arv_playlist,playlist);
    if(retorno == 1){
        printf("\n\nPlaylist %s inserido com sucesso!",playlist->titulo);
    }else if(retorno == 0) {
        printf("\n\nPlaylist %s ja existe",playlist->titulo); 
    }else if (retorno == -1)
        printf("ERRO ao alocar menoria\n");
}
void _InserirMusicaPlayList(ARV_ARTISTA *arv_artista,ARV_PLAYLIST *arv_playlist){
    if (arv_playlist != NULL){
        char playlist[50];
        printf("--- ADICIONAR MUSICA EM UMA PLAYLIST ---\n\nTitulo da playlist: ");
        scanf(" %49[^\n]",playlist);
        ARV_PLAYLIST *buscar_playlist=buscarPlayList(arv_playlist,playlist);
        if (buscar_playlist){
            char musica[TAMANHO];
            char album[TAMANHO]; 
            char artista[TAMANHO];
            printf("\nTitulo da artista: ");
            scanf(" %49[^\n]",artista);
            printf("Titulo da album: ");
            scanf(" %49[^\n]",album);
            printf("Titulo da musica: ");
            scanf(" %49[^\n]",musica);
            printf("\n\n");
            int retorno = inserirMusicaPlayList(arv_artista,buscar_playlist,artista,album,musica);
            if (retorno == 1)
                printf("Musica %s inserida na playlist %s com sucesso!",musica,playlist);
            else if (retorno == 0)
                printf("Ja existe na Playlit");
            else if (retorno == -1)
                printf("ERRO ao alocar menoria");
            else if (retorno == -2)
                printf("ERRO ao alocar menoria");
            else if(retorno == -3)
                printf("Musica nao encontrado");
            else if(retorno == -4)
                printf("Album nao encontrado");
            else if (retorno == -5)  
                printf("Artista nao encontrado");    
        } 
    }  
}
// XIV
void _ImprimirPlayList(ARV_PLAYLIST *arv_playlist){
    if (arv_playlist){
        printf("---TODOS OS DADOS DE UM DETERMINADA PLAYLIST---\nTitulo da playList: ");
        char titulo[TAMANHO];
        scanf(" %49[^\n]",titulo);
        printf("\n\n");
        int retorno = imprimirPlayList(arv_playlist,titulo);
        if(retorno == 0){
            printf("Playlist %s nao possui musica",titulo);
        }else if(retorno == -1){
            printf("Playlist %s nao encontrada",titulo);
        }
    }else{
        printf("\n\nNenhuma playlist cadastrada");
    }
}
// XV
void _RemoverMusicaPL(ARV_PLAYLIST *arv_playlist){
    if (arv_playlist){
        char titulo[TAMANHO];
        printf("\n--- REMOVER MUSICA DE UMA DETERMINADA PLAYLLIST ---\nTitulo da PlayList: ");
        scanf(" %49[^\n]",titulo);
        ARV_PLAYLIST *buscar_playlist = buscarPlayList(arv_playlist,titulo);
        if(buscar_playlist){
            MUSICAPL *musicaPL = (MUSICAPL*)malloc(sizeof(MUSICAPL));
            if (musicaPL){           
                printf("\nTitulo da artista: ");
                scanf(" %49[^\n]",musicaPL->artista);
                printf("Titulo da album: ");
                scanf(" %49[^\n]",musicaPL->album);
                printf("Titulo da musica: ");
                scanf(" %49[^\n]",musicaPL->musica);
                printf("\n\n");
                int retorno = removerMusicaPL(&buscar_playlist->playlist->musicaPL,musicaPL);
                if(retorno == 1) 
                    printf("\n\nMusica %s removida com sucesso!",musicaPL->musica);
                else if(retorno == 0)
                    printf("\n\nMusica %s nao removida da Playlist",musicaPL->musica);
                else if(retorno == -1) 
                    printf("\n\nERRO ao alocar menoria"); 
            }else{
                printf("ERRO ao alocar menoria");
            } 
        }else{
            printf("\n\nPlaylist nao encontrada");
        }
    }else{
        printf("\n\nPlaylist esta vazia");
    }
}
// XVI
void _RemoverPlayList(ARV_PLAYLIST *arv_playlist){
    if (arv_playlist){
        char titulo[TAMANHO];
        printf("\n--- REMOVER UMA PLAYLLIST ---\nDigite o titulo da Playlist: ");
        scanf(" %49[^\n]",titulo);
        int retorno = removerPlayList(&arv_playlist,titulo);
        if (retorno)printf("\n\nPlayList %s removida com sucesso!",titulo);
        else printf("\n\nPlayList %s nao encontrada",titulo);   
    }
}
void _EncontraRemoveMusica(ARV_ARTISTA *arv_artista,ARV_PLAYLIST *arv_playlist){
    if (arv_artista){
        MUSICAPL *musicaPL = (MUSICAPL*)malloc(sizeof(MUSICAPL));
        if(musicaPL){
            printf("\n--- REMOVER MUSICA DE UM DETERMINADO ALBUM ---\nNome do artista: ");
            scanf(" %49[^\n]",musicaPL->artista); 
            printf("Titulo da album: ");
            scanf(" %49[^\n]",musicaPL->album);
            printf("Titulo da musica: ");
            scanf(" %49[^\n]",musicaPL->musica);
            printf("\n\n");
            int retorno = encontraRemoveMusica(arv_artista,arv_playlist,musicaPL);
            if (retorno == 1)
                printf("\n\nMusica %s removida com sucesso!",musicaPL->musica);
            else if (retorno == 0)
                printf("\n\nMusica %s nao existe",musicaPL->musica);
            else if (retorno == -1)
                printf("\n\nMusica %s nao pertence ao album %s",musicaPL->musica,musicaPL->musica);
            else if (retorno == -2)
                printf("\n\nMusica %s nao pertence ao artista %s",musicaPL->musica,musicaPL->artista);
            else if (retorno == -3)
                printf("\n\nMusica %s pertance a uma playlist pois nao pode ser removida",musicaPL->musica); 
        }else{
            printf("ERRO ao alocar menoria");
        }      
    }else{
        printf("\n\nNenhum Artista Cadastrado");
    }  
}

void menu(){
    printf("\n\n--- ADICIONAR ---\n[1] - Inserir do Arquivo\n[2] - Artista\n[3] - Album\n[4] - Musica\n[5] - PlayList\n[6] - Musica PlayList\n");
    printf("\n--- IMPRIMIR ---\n[7] - Artista\n[8] - Album\n[9] - Musica\n[10] - Artista Tipo\n[11] - Artista Estilo\n[12] - Artista Tipo Estilo\n[13] - Album ano\n[14] - Todos os Album Ano\n[15] - Dados Musica\n[16] - PlayList\n");
    printf("\n--- REMOVER ---\n[17] - Remover musica PlayList\n[18] - Remover PlayList\n[19] - Remover Musica\n[0] - Sair\n");
}

int main(){
    system("cls");
     
    ARV_ARTISTA *arv_artista;
    arv_artista=NULL;
    ARV_PLAYLIST *arv_playlist;
    arv_playlist=NULL;
    int op;
    // int i;
    // double t,r;
    while (1){
        menu();
        scanf("%d",&op); 
        if(op == 0)break;
        switch (op){
            case 1:
                printf("\n\n");
                    // for (i = 0; i < 30; i++){
                    // t = 
                       _InserirArtArquivo(&arv_artista);
                    //     r+=t;
                    //     freeArtista(&arv_artista);
                    // }
                    // printf("\nMedia de tempo: %.2f",r/30); 
                    _InserirAlbArquivo(arv_artista);
                    _InserirMuscArquivo(arv_artista);
                printf("\n\n");
                break;
            case 2:
            // I  
                _InserirArtTeclado(&arv_artista);
                break; 
            
            case 3:
            // II
                printf("\n\n");
                _InserirAlbTecaldo(arv_artista);
                printf("\n\n");
                break;     
            case 4:
            // III
                printf("\n\n");
                _InserirMuscTeclado(arv_artista);
                printf("\n\n");
                break;
            case 5:
            // XIII
                printf("\n\n");
                _InserirPlayList(&arv_playlist);
                printf("\n\n");
                break;
            case 6:
                printf("\n\n");
                _InserirMusicaPlayList(arv_artista,arv_playlist);
                printf("\n\n");
                break;
            case 7:
            // IV
                printf("\n\n");
                _ImprimirArtista(arv_artista);
                printf("\n\n");
                break;
            case 8:
            // IX
                printf("\n\n");
                _ImprimirAlbuns(arv_artista);
                printf("\n\n");
                break;
            case 9:
            // X
                // char a[50];
                // char b[50];
                // scanf("%s %s",a,b);
                printf("\n\n");
                // for (i = 0; i < 30; i++){
                    // t =
                    _ImprimirMusica(arv_artista);
                //     r+=t;
                // } 
                // printf("\nMedia de tempo: %f",r/30); 
                printf("\n\n");
                break;
            case 10:
            // V
                printf("\n\n");
                _ImpArtistaTipo(arv_artista);
                printf("\n\n");
                break;
            case 11:
            // VI
                printf("\n\n");
                _ImpArtistaEstilo(arv_artista);
                printf("\n\n");
                break;
            case 12:
            // VII
                printf("\n\n");
                _ImpArtistaTipoEstilo(arv_artista);
                printf("\n\n");
                break;
            case 13:
            // IV
                printf("\n\n");
                _ImprimirAlbumAno(arv_artista);
                printf("\n\n");
                break;
            case 14:
            // IX
                printf("\n\n");
                _ImpAlbumAnoTodos(arv_artista);
                printf("\n\n");
                break;
            case 15:
                printf("\n\n");
                _DadosMusica(arv_artista);
                printf("\n\n");
                break;
            case 16:
                printf("\n\n");
                _ImprimirPlayList(arv_playlist);
                printf("\n\n");
                break;
            case 17:
                printf("\n\n");
                _RemoverMusicaPL(arv_playlist);
                printf("\n\n");
                break;
            case 18:
                printf("\n\n");
                _RemoverPlayList(arv_playlist);
                printf("\n\n");
                break;
            case 19:
                printf("\n\n");
                _EncontraRemoveMusica(arv_artista,arv_playlist);
                printf("\n\n");
                break;
            default:
                printf("Opcao Invalida\n");
                break;
        }
    }
    return 0;
}