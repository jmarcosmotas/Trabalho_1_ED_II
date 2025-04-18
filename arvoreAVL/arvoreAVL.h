#ifndef ARVORESAVL_H
#define ARVORESAVL_H

    #define TAMANHO 50
    //Struct Musicas
    typedef struct{
        char titulo[TAMANHO];
        float quant_munitos;
        int altura;
    }MUSICA;
    typedef struct ARV_MUSICA{
        MUSICA *musica;
        struct ARV_MUSICA *direita;
        struct ARV_MUSICA *esquerda;
    }ARV_MUSICA;
    
    //Struct Albuns
    typedef struct{
        char titulo[TAMANHO];
        int ano_lancamento;
        int quant_musica;
        int altura;
        ARV_MUSICA *musicas;
    }ALBUNS;
    
    typedef struct ARV_ALBUNS{
        ALBUNS *albuns;
        struct ARV_ALBUNS *direita;
        struct ARV_ALBUNS *esquerda;
    }ARV_ALBUNS;
    
    //Struct Artista
    typedef struct{
        char nome[TAMANHO];
        char tipo[TAMANHO];
        char estilo[TAMANHO];
        int quant_albuns;
        int altura;
        ARV_ALBUNS *albuns;
    }ARTISTA;
    typedef struct ARV_ARTISTA{
        ARTISTA *artista;
        struct ARV_ARTISTA *direita;
        struct ARV_ARTISTA *esquerda;
    }ARV_ARTISTA;

    //Struct Playlist Musica
    typedef struct{
        char musica[TAMANHO];
        char artista[TAMANHO];
        char album[TAMANHO];
        int altura;
    }MUSICAPL;
    typedef struct ARV_MUSICAPL{
        MUSICAPL *musicapl;
        struct ARV_MUSICAPL *direita;
        struct ARV_MUSICAPL *esquerda;
    }ARV_MUSICAPL;

    //Struct Playlist
    typedef struct{
        char titulo[TAMANHO];
        int altura;
        ARV_MUSICAPL *musicaPL;
    }PLAYLIST;
    typedef struct ARV_PLAYLIST{
        PLAYLIST *playlist;
        struct ARV_PLAYLIST *direita;
        struct ARV_PLAYLIST *esquerda;
    }ARV_PLAYLIST;

    ARV_ALBUNS* buscarAlbum(ARV_ALBUNS *raiz,char *string);
    ARV_ARTISTA* buscarArtista(ARV_ARTISTA *raiz,char *nome);
    ARV_PLAYLIST* buscarPlayList(ARV_PLAYLIST *raiz,char *titulo);
    ARV_MUSICAPL* buscarMusicaPL(ARV_MUSICAPL*raiz,MUSICAPL *musicaPL);

    // I
    int inserirArtista(ARV_ARTISTA **raiz,ARTISTA *artista);
    // II
    int inserirAlbuns(ARV_ALBUNS **raiz,ALBUNS *albuns);
    // III
    int inserirMusica(ARV_MUSICA **raiz,MUSICA *musica);
    // IV
    void imprimirArtista(ARV_ARTISTA *raiz);
    // V
    void impArtistaTipo(ARV_ARTISTA *raiz,char *tipo);
    // VI
    void impArtistaEstilo(ARV_ARTISTA *raiz,char *estilo);
    // VII
    void impArtistaTipoEstilo(ARV_ARTISTA *raiz,char *tipo,char *estilo);
    // VIII
    void imprimirAlbuns(ARV_ALBUNS *raiz);
    // IX
    void impAlbumAno(ARV_ALBUNS *raiz,int *ano);
    // X
    void imprimirMusica(ARV_MUSICA *raiz);
    // XI
    void impAlbumAnoTodos(ARV_ARTISTA *raiz,int *ano);
    // XII

    // XIII
    int inserirPlayList(ARV_PLAYLIST **raiz,PLAYLIST *playlist);
    void inserirMusicaPlayList(ARV_ARTISTA *arv_artista,ARV_PLAYLIST *playlista,char *musica,char *artista,char *album);
    // XIV
    void imprimirPlayList(ARV_PLAYLIST *raiz);
    // XV 
    int removerMusicaPL(ARV_MUSICAPL **raiz,MUSICAPL *musicaPL);
    // XVI
    int removerPlayList(ARV_PLAYLIST **raiz,char *titulo);
    // XVII
    void encontraRemoveMusica(ARV_ARTISTA *avr_artista,ARV_PLAYLIST *arv_playlist,MUSICAPL *musicaPl);
#endif