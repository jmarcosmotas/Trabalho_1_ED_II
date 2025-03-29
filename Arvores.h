#ifndef ARVORES_H
#define ARVORES_H
    //Struct Musicas
    typedef struct{
        char titulo[50];
        float quant_munitos;
    }MUSICA;
    typedef struct ARV_MUSICA{
        MUSICA *musica;
        struct ARV_MUSICA *direita;
        struct ARV_MUSICA *esquerda;
    }ARV_MUSICA;
    
    //Struct Albuns
    typedef struct{
        char titulo[50];
        int ano_lancamento;
        int quant_musica;
        ARV_MUSICA *musicas;
    }ALBUNS;
    
    typedef struct ARV_ALBUNS{
        ALBUNS *albuns;
        struct ARV_ALBUNS *direita;
        struct ARV_ALBUNS *esquerda;
    }ARV_ALBUNS;
    
    //Struct Artista
    typedef struct{
        char nome[50];
        char tipo[50];
        char estilo[50];
        int quant_albuns;
        ARV_ALBUNS *albuns;
    }ARTISTA;
    typedef struct ARV_ARTISTA{
        ARTISTA *artista;
        struct ARV_ARTISTA *direita;
        struct ARV_ARTISTA *esquerda;
    }ARV_ARTISTA;

    typedef struct{

    }PLAYLIST;
    typedef struct ARV_PLAYLIST{
        PLAYLIST *playlist;
        struct ARV_PLAYLIST *direita;
        struct ARV_PLAYLIST *esquerda;
    }ARV_PLAYLIST;

    ARV_ALBUNS* buscarAlbum(ARV_ALBUNS *raiz,char *string);
    ARV_ARTISTA* buscarArtista(ARV_ARTISTA *raiz,char *nome);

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

#endif