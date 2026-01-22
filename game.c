#include "game.h"

#include "denda.h"
#include "ebentoak.h"
#include "erorketa.h"
#include "graphics.h"
#include "imagen.h"
#include "orokorrak.h"
#include "player.h"
#include "soinua.h"
#include "tanke.h"
#include "text.h"

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int gameRun(void)
{
    int jarraitu, seg, frameknt;
    int fondoid, dendaid;
    int playerid[4], bihotza[3];
    int txatarrita = -1;
    int V, spawnProb;
    int ebentu;
    int denda_aktibo = 0;
    int salto = 0;
    int eskudo = 0;
    int tabla = -1;
    int letxuga = 0;
    int tipula = 0;
    int piperra = 0;
    int bota = 1;
    int tankie = -1;
    int tanke_sound = -1;
    int hilda = -1;
    int balor=-1;

    int ezker[2], eskubi[2];
    int frameL = 0, spriteL = 0;
    int frameR = 0, spriteR = 0;
    int dirua = 0;

    Player player;
    ErorketaSistema bonbak;
    ErorketaSistema txatarra;
    Tanke tanke;

    cargarRecursos(&fondoid, &dendaid, playerid, bihotza, &txatarrita, &tabla, &tankie);


    erorketaHasieratu(&bonbak, 20, BOMBA, MISIL_W, MISIL_H, BOMBA_OFFX, BOMBA_OFFY);
    erorketaHasieratu(&txatarra, 5, TXATARRA, TX_W, TX_H, TXATARRA_OFFX, TXATARRA_OFFY);
    tankeHasieratu(&tanke, tankie, 590, 12);
    iniciarPlayer(&player);

    iniciarValores(&jarraitu, &seg, &frameknt, &V, &spawnProb);

    tanke_sound = loadSound(TANK_SOUND);
    hilda = loadSound(MUERTE);
    if (tanke_sound == -1)
    {
        printf("Error: No se pudo cargar el sonido del tanque\n");
    }

    ezker[0] = playerid[0];
    ezker[1] = playerid[1];
    eskubi[0] = playerid[2];
    eskubi[1] = playerid[3];

    srand((unsigned)time(NULL));
    textuaGaitu("stocky.ttf", 40);

    gameReset(&jarraitu, &seg, &frameknt, &V, &spawnProb, &denda_aktibo, &salto, &eskudo, &letxuga, &tipula, &piperra,
              &bota, &dirua, &frameL, &spriteL, &frameR, &spriteR, &player, fondoid, dendaid, playerid, bihotza,
              txatarrita, tabla, &bonbak, &txatarra);
    iniciarPlayer(&player);

    while (jarraitu)
    {
        ebentu = ebentuaJasoGertatuBada();

        if (ebentu == TECLA_m)
        {
            toggleMusic();
        }
        if (denda_aktibo && ebentu != SDLK_ESCAPE)
        {
            erosketa(&dirua, ebentu, &salto, &player.bizitza, &eskudo, &player.abiadura, &V, &bota, &tipula, &letxuga,
                     &piperra);
        }
        if (!denda_aktibo && ebentu == TECLA_d)
        {
            denda_aktibo = 1;
            denaEzkutatu(fondoid, playerid, bihotza, &bonbak, &txatarra, txatarrita);
            dendaErakutsi(dendaid);
        }
        else if (denda_aktibo && ebentu == SDLK_ESCAPE)
        {
            denda_aktibo = 0;
            dendaItxi(dendaid);

            irudiaMugitu(fondoid, 0, 0);
        }
        else if (!denda_aktibo)
        {

            if (ebentu == GERTAERA_IRTEN || ebentu == SDLK_ESCAPE)
            {
                jarraitu = 0;
            }

            eguneratuDenbora(&frameknt, &seg);
            eguneratuPlayer(&player, ebentu, playerid, ezker, eskubi, &frameL, &spriteL, &frameR, &spriteR, bota);

            eguneratuBonbak(&bonbak, &player, V, spawnProb, &eskudo);
            eguneratuTxatarra(&txatarra, &player, V - 2, spawnProb + 20, &dirua);
            irudiaMugitu(fondoid, 0, 0);

            if (player.bizitza <= 0)
            {
                playSound(hilda);
                SDL_Delay(1000);
                jarraitu = 0;
            }
        }

        if (seg > 20)
        {
            tankeEguneratu(&tanke, SCREEN_WIDTH);
            tankeDibujatu(&tanke);
            if(balor==0)
            {
                playSound(tanke_sound);
            }
            balor++;

            if (tankeKolisioa(&tanke, player.x, player.y, player.w, player.h))
            {
                if (eskudo >= 2)
                {
                    eskudo -= 2;
                }
                else if (eskudo == 1)
                {
                    eskudo = 0;
                    player.bizitza--;
                }
                else
                {
                    player.bizitza -= 2;
                    if (player.bizitza < 0)
                    {
                        player.bizitza = 0;
                    }
                }

                tanke.x = -2500;

                // reproducirSonido(SONIDO_COLISION);
            }
        }

        pantailaGarbitu();
        irudiakMarraztu();
        marraztuKontadoreak(bota, eskudo, letxuga, piperra, tipula);

        if (!denda_aktibo)
        {
            irudiaMugitu(txatarrita, 1210, 230);
            marraztuHUD(&player, bihotza, seg, dirua, tabla);
        }
        if (denda_aktibo)
        {
            char buf[64];
            sprintf(buf, " %d", dirua);
            textuaIdatzi(840, 325, buf);
        }

        pantailaBerriztu();
        SDL_Delay(16);
    }

    erorketaItxi(&bonbak);
    erorketaItxi(&txatarra);
    textuaDesgaitu();
    soundsUnload();

    return seg;
}

void iniciarValores(int *jarraitu, int *seg, int *frameknt, int *V, int *spawnProb)
{
    *jarraitu = 1;
    *seg = 0;
    *frameknt = 0;

    *V = 6;
    *spawnProb = 30;
}

void cargarRecursos(int *fondoid, int *dendaid, int playerid[4], int bihotza[3], int *txatarrita, int *tabla,
                    int *tankie)
{

    *dendaid = irudiaKargatu(DENDA);
    *fondoid = irudiaKargatu(FONDO);

    *txatarrita = irudiaKargatu(TXATARRA_TXIKI);
    *tabla = irudiaKargatu(TABLA);

    bihotza[0] = irudiaKargatu(BIHOTZA1);
    bihotza[1] = irudiaKargatu(BIHOTZA2);
    bihotza[2] = irudiaKargatu(BIHOTZA3);

    playerid[0] = irudiaKargatu(JOKOA_PLAYER_IMAGE);
    playerid[1] = irudiaKargatu(JOKOA_PLAYER_IMAGE_2);
    playerid[2] = irudiaKargatu(JOKOA_PLAYER_IMAGE_3);
    playerid[3] = irudiaKargatu(JOKOA_PLAYER_IMAGE_4);
    *tankie = irudiaKargatu(TANK);

    irudiaMugitu(*dendaid, -2000, -2000);
    irudiaMugitu(*txatarrita, -2000, -2000);
    irudiaMugitu(*tankie, -2000, -2000);
    for (int i = 0; i < 4; i++)
    {
        irudiaMugitu(playerid[i], -2000, -2000);
    }
}

void iniciarPlayer(Player *player)
{
    playerInit(player, 600, 670, 64, 64, 10, 3);
}

void eguneratuDenbora(int *frameknt, int *seg)
{
    (*frameknt)++;
    if (*frameknt >= 60)
    {
        *frameknt = 0;
        (*seg)++;
    }
}

void eguneratuPlayer(Player *player, int ebentu, int playerid[4], int ezker[2], int eskubi[2], int *frameL,
                     int *spriteL, int *frameR, int *spriteR, int bota)
{
    // Actualizar la posición del jugador
    playerMugitu(player, ebentu, PANTAILA_W, PANTAILA_H, bota);

    // Ocultar todos los sprites
    for (int i = 0; i < 4; i++)
    {
        irudiaMugitu(playerid[i], -2000, -2000);
    }

    // Mostrar el sprite correcto según el estado y dirección del jugador
    if (player->salta || !player->enSuelo)
    {
        // Si está saltando, mostrar sprite de salto según la dirección
        if (player->ultimaDireccion == -1)
        {
            irudiaMugitu(playerid[1], player->x, player->y); // Salto izquierda
        }
        else
        {
            irudiaMugitu(playerid[1], player->x, player->y); // Salto derecha (puedes usar otro sprite si quieres)
        }
    }
    else if (ebentu == TECLA_LEFT)
    {
        // Animación cuando se mueve a la izquierda
        playerAnimatu_ezker(frameL, spriteL, ezker, player->x, player->y);
    }
    else if (ebentu == TECLA_RIGHT)
    {
        // Animación cuando se mueve a la derecha
        playerAnimatu_eskubi(frameR, spriteR, eskubi, player->x, player->y);
    }
    else
    {
        // Quieto - mostrar sprite según la última dirección
        if (player->ultimaDireccion == -1)
        {
            irudiaMugitu(ezker[0], player->x, player->y); // Primer sprite de izquierda (parado)
        }
        else
        {
            irudiaMugitu(eskubi[0], player->x, player->y); // Primer sprite de derecha (parado)
        }
    }
}

void eguneratuBonbak(ErorketaSistema *bonbak, Player *player, int V, int spawnProb, int *eskudo)
{
    if ((rand() % spawnProb) == 0)
    {
        int x = rand() % (PANTAILA_W - MISIL_W);
        erorketaSortu(bonbak, x, -MISIL_H, V);
    }

    erorketaEguneratu(bonbak, PANTAILA_H);
    erorketaMarraztu(bonbak);

    if (erorketaKolisione(bonbak, player->x, player->y, player->w, player->h))
    {
        if (*eskudo > 0)
        {
            (*eskudo)--;
        }
        else
        {
            player->bizitza--;
        }
    }
}

void eguneratuTxatarra(ErorketaSistema *txatarra, Player *player, int V, int spawnProb, int *dirua)
{
    if ((rand() % spawnProb) == 0)
    {
        int x = rand() % (PANTAILA_W - TX_W);
        erorketaSortu(txatarra, x, -TX_H, V);
    }

    erorketaEguneratu(txatarra, PANTAILA_H);
    erorketaMarraztu(txatarra);

    if (erorketaKolisione(txatarra, player->x, player->y, player->w, player->h))
    {
        (*dirua) += 5;
    }
}

void marraztuHUD(Player *player, int bihotza[3], int seg, int dirua, int tabla)
{
    char buf[64];
    sprintf(buf, "Denbora: %d", seg);
    char bufa[64];
    sprintf(bufa, "%d", dirua);

    for (int i = 0; i < 3; i++)
    {
        if (i < player->bizitza)
        {
            irudiaMugitu(bihotza[i], 50 + i * 50, 30);
        }
        else
        {
            irudiaMugitu(bihotza[i], -1000, -1000);
        }
    }
    irudiaMugitu(tabla, 1150, -50);

    textuaIdatzi(1250, 190, buf);
    textuaIdatzi(1400, 250, bufa);
}
void marraztuKontadoreak(int bota, int eskudo, int letxuga, int piperra, int tipula)
{
    char buf1[32], buf2[32], buf3[32], buf4[32];

    sprintf(buf1, "%d", bota);
    sprintf(buf2, "%d", tipula);
    sprintf(buf3, "%d", piperra);
    sprintf(buf4, "%d", eskudo);

    textuaIdatzi(1191, 137, buf1);
    textuaIdatzi(1288, 137, buf2);
    textuaIdatzi(1386, 137, buf3);
    textuaIdatzi(1485, 137, buf4);
}
void gameReset(int *jarraitu, int *seg, int *frameknt, int *V, int *spawnProb, int *denda_aktibo, int *salto,
               int *eskudo, int *letxuga, int *tipula, int *piperra, int *bota, int *dirua, int *frameL, int *spriteL,
               int *frameR, int *spriteR, Player *player, int fondoid, int dendaid, int playerid[4], int bihotza[3],
               int txatarrita, int tabla, ErorketaSistema *bonbak, ErorketaSistema *txatarra)
{

    *jarraitu = 1;
    *seg = 0;
    *frameknt = 0;
    *V = 6;
    *spawnProb = 30;
    *denda_aktibo = 0;
    *salto = 0;
    *eskudo = 0;
    *letxuga = 0;
    *tipula = 0;
    *piperra = 0;
    *bota = 0;

    *dirua = 50;

    *frameL = 0;
    *spriteL = 0;
    *frameR = 0;
    *spriteR = 0;

    irudiaMugitu(dendaid, -2000, -2000);

    irudiaMugitu(fondoid, 0, 0);

    iniciarPlayer(player);

    irudiaMugitu(playerid[0], -2000, -2000);
    irudiaMugitu(playerid[1], -2000, -2000);
    irudiaMugitu(playerid[3], -2000, -2000);
    irudiaMugitu(playerid[2], player->x, player->y);

    irudiaMugitu(txatarrita, 1210, 230);
    irudiaMugitu(tabla, 1150, -50);

    for (int i = 0; i < 3; i++)
    {
        irudiaMugitu(bihotza[i], 50 + i * 50, 30);
    }

    erorketaItxi(bonbak);
    erorketaItxi(txatarra);

    erorketaHasieratu(bonbak, 70, BOMBA, MISIL_W, MISIL_H, BOMBA_OFFX, BOMBA_OFFY);
    erorketaHasieratu(txatarra, 5, TXATARRA, TX_W, TX_H, TXATARRA_OFFX, TXATARRA_OFFY);
}
