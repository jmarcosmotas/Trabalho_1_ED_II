#ifndef ARVOREALV_H
#define ARVOREAVL_H

    #define TAMANHO 50
    //Struct Musicas
    typedef struct{
        char titulo[TAMANHO];
        float quant_munitos;

    }MUSICA;
    typedef struct ARV_MUSICA{
        MUSICA *musica;
        int altura;
        struct ARV_MUSICA *direita;
        struct ARV_MUSICA *esquerda;
    }ARV_MUSICA;
    
    //Struct Albuns
    typedef struct{
        char titulo[TAMANHO];
        int ano_lancamento;
        int quant_musica;
        
        ARV_MUSICA *musicas;
    }ALBUNS;
    typedef struct ARV_ALBUNS{
        ALBUNS *albuns;
        int altura;
        struct ARV_ALBUNS *direita;
        struct ARV_ALBUNS *esquerda;
    }ARV_ALBUNS;
    
    //Struct Artista
    typedef struct{
        char nome[TAMANHO];
        char tipo[TAMANHO];
        char estilo[TAMANHO];
        int quant_albuns;
        
        ARV_ALBUNS *albuns;
    }ARTISTA;
    typedef struct ARV_ARTISTA{
        ARTISTA *artista;
        int altura;
        struct ARV_ARTISTA *direita;
        struct ARV_ARTISTA *esquerda;
    }ARV_ARTISTA;

    //Struct Playlist Musica
    typedef struct{
        char musica[TAMANHO];
        char artista[TAMANHO];
        char album[TAMANHO];
    }MUSICAPL;
    typedef struct ARV_MUSICAPL{
        MUSICAPL *musicapl;
        int altura;
        struct ARV_MUSICAPL *direita;
        struct ARV_MUSICAPL *esquerda;
    }ARV_MUSICAPL;

    //Struct Playlist
    typedef struct{
        char titulo[TAMANHO];
        ARV_MUSICAPL *musicaPL;
    }PLAYLIST;
    typedef struct ARV_PLAYLIST{
        PLAYLIST *playlist;
        int altura;
        struct ARV_PLAYLIST *direita;
        struct ARV_PLAYLIST *esquerda;
    }ARV_PLAYLIST;

    ARV_PLAYLIST* buscarPlayList(ARV_PLAYLIST *raiz,char *titulo);
    // I
    int inserirArtista(ARV_ARTISTA **raiz,ARTISTA *artista);
    // II
    int adicionarAlbum(ARV_ARTISTA *arv_artista,char *artista,ALBUNS *album);
    // III
    int adicionarMusica(ARV_ARTISTA *arv_artista,char *artista,char *album,MUSICA *musica);
    // IV
    void imprimirArtista(ARV_ARTISTA *raiz);
    // V
    int impArtistaTipo(ARV_ARTISTA *raiz,char *tipo);
    // VI
    int impArtistaEstilo(ARV_ARTISTA *raiz, char *estilo);
    // VII
    int impArtistaTipoEstilo(ARV_ARTISTA *raiz,char *tipo,char *estilo);
    // VIII
    int imprimirAlbuns(ARV_ARTISTA *arv_artista,char *album);
    // IX
    int imprimirAlbumAno(ARV_ARTISTA *arv_artista,char *nome,int *ano);
    // X
    int imprimirMusica(ARV_ARTISTA *arv_artista,char *nome,char *titulo);
    // XI
    int impAlbumAnoTodos(ARV_ARTISTA *raiz,int *ano);
    // XII
    int dadosMusica(ARV_ARTISTA *arv_artista,char *titulo);
    // XIII
    int inserirPlayList(ARV_PLAYLIST **raiz,PLAYLIST *playlist);
    int inserirMusicaPlayList(ARV_ARTISTA *arv_artista,ARV_PLAYLIST *playlista,char *musica,char *artista,char *album);
    // XIV
    int imprimirPlayList(ARV_PLAYLIST *raiz,char *titulo);
    // XV 
    int removerMusicaPL(ARV_MUSICAPL **raiz,MUSICAPL *musicaPL);
    // XVI
    int removerPlayList(ARV_PLAYLIST **raiz,char *titulo);
    // XVII
    int encontraRemoveMusica(ARV_ARTISTA *avr_artista,ARV_PLAYLIST *arv_playlist,MUSICAPL *musicaPl);
    
    // Funçoes adicionais
    void freeArtista(ARV_ARTISTA **raiz);
#endif