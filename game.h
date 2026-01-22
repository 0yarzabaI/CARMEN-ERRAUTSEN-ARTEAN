    #ifndef GAME_H
    #define GAME_H

    #include "player.h"
    #include "erorketa.h"
    #include "denda.h"

    typedef enum
    {
        JOLASTEN_MODUA,
        DENDA_MODUA
    } JOKU_MODUA;

    #define BOMBA "./img/bomba_200.bmp"
    #define JOKOA_PLAYER_IMAGE "./img/ezker_korrika_200_1.bmp"
    #define JOKOA_PLAYER_IMAGE_2 "./img/onez_ezker.bmp"
    #define JOKOA_PLAYER_IMAGE_3 "./img/eskubi_korrika.bmp"
    #define JOKOA_PLAYER_IMAGE_4 "./img/eskubi_oinez.bmp"
    #define FONDO "./img/kampo.bmp"
    #define BIHOTZA1 "./img/bihotza.bmp"
    #define BIHOTZA2 "./img/bihotza.bmp"
    #define BIHOTZA3 "./img/bihotza.bmp"
    #define DENDA "./img/dendaAzken.bmp"
    #define TXATARRA "./img/txatarra_200.bmp"
    #define TXATARRA_TXIKI "./img/txatarra_kuadro.bmp"
    #define TABLA "./img/XOXOTEorg.bmp"
    #define TANK "./img/tank.bmp"
    #define TANK_SOUND "./sound/tanke_top.wav"
    #define MUERTE "./sound/muerte.wav"


    #define MISIL_W 44
    #define MISIL_H 96

    #define PANTAILA_W 1536
    #define PANTAILA_H 1024

    #define JOKALARI_W 54
    #define JOKALARI_H 44

    #define TX_W 200
    #define TX_H 200

    int gameRun(void);
    void iniciarValores(int *jarraitu, int *seg, int *frameknt, int *V, int *spawnProb);
    void cargarRecursos(int *fondoid, int *dendaid, int playerid[4], int bihotza[3], int *txatarrita, int *tabla,int*tankie);
    void iniciarPlayer(Player *player);

    void eguneratuDenbora(int *frameknt, int *seg);
    void eguneratuPlayer(Player *player, int ebentu, int playerid[4], int ezker[2], int eskubi[2], int *frameL,
                        int *spriteL, int *frameR, int *spriteR,int bota);

    void eguneratuBonbak(ErorketaSistema *bonbak, Player *player, int V, int spawnProb,int *eskudo);
    void eguneratuTxatarra(ErorketaSistema *txatarra, Player *player, int V, int spawnProb, int *dirua);
    void marraztuHUD(Player *player, int bihotza[3], int seg,int dirua,int tabla);
    void marraztuKontadoreak(int bota, int eskudo, int letxuga, int piperra,int tipula);
    void gameReset(int *jarraitu, int *seg, int *frameknt, int *V, int *spawnProb, int *denda_aktibo, int *salto,
                int *eskudo, int *letxuga, int *tipula, int *piperra, int *bota, int *dirua, int *frameL, int *spriteL,
                int *frameR, int *spriteR, Player *player, int fondoid, int dendaid, int playerid[4], int bihotza[3],
                int txatarrita, int tabla, ErorketaSistema *bonbak, ErorketaSistema *txatarra);

    #endif