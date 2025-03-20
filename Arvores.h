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

    void inserirMusica(ARV_MUSICA **raiz,MUSICA *musica);
    void inserirAlbuns(ARV_ALBUNS **raiz,ALBUNS *albuns);
    void inserirArtista(ARV_ARTISTA **raiz,ARTISTA *artista);
    ARV_ALBUNS* buscarAlbum(ARV_ALBUNS *raiz,char *string);
    ARV_ARTISTA* buscarArtista(ARV_ARTISTA *raiz,char *nome);
    void imprimirMusica(ARV_MUSICA *raiz);
    void imprimirAlbuns(ARV_ALBUNS *raiz);
    void imprimirArtista(ARV_ARTISTA *raiz);

#endif