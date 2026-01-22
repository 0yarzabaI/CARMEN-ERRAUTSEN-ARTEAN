#include "jokua.h"
#include "ebentoak.h"
#include "imagen.h"
#include "lib/istoria/pantailak.h"
#include "lib/istoria/puntuazioa.h"
#include "lib/jolasa/game.h"
#include "soinua.h"
#include <SDL.h>
#include <stdio.h>

int jokua(void)
{
    int denborak[MAX_DENBORAK];
    int kop = 0;
    int denboraAzkena = 0;
    int irudiAmaiera = -1;
    int akzioa = 0;

    if (sgHasieratu() == -1)
    {
        fprintf(stderr, "Unable to set video: %s\n", SDL_GetError());
        return 1;
    }

    audioInit();
    loadTheMusic(AUDIOA);
    playMusic();

    istorioaLoop();
    denboraAzkena = gameRun();
    akzioa = game_over(denboraAzkena);

    kop = denboraGordeEtaKargatu("denborak.txt", denboraAzkena, denborak, MAX_DENBORAK);

    irudiAmaiera = irudiaKargatu(RESULTAUEK);
    amaieraPantailaAnimatua(irudiAmaiera, denborak, kop);

    audioTerminate();
    sgItxi();
    return 0;
}

/*
int jokua(void)
{
    int running = 1;

    int denborak[MAX_DENBORAK];
    int kop = 0;
    int denboraAzkena = 0;
    int irudiAmaiera = -1;
    int kont = 0;
    int akzioa = 0;

    if (sgHasieratu() == -1)
    {
        fprintf(stderr, "Unable to set video: %s\n", SDL_GetError());
        return 1;
    }

    audioInit();
    loadTheMusic(AUDIOA);
    playMusic();

    while (running)
    {
        if (kont == 0)
        {
            istorioaLoop();

            denboraAzkena = gameRun();

            akzioa = game_over(denboraAzkena);
        }
        kont++;

        kop = denboraGordeEtaKargatu("denborak.txt", denboraAzkena, denborak, MAX_DENBORAK);

        switch (akzioa)
        {
        case GO_RETRY:
            denboraAzkena = gameRun();
            akzioa = game_over(denboraAzkena);
            break;

        case GO_HOME:
            istorioaLoop();
            denboraAzkena = gameRun();
            akzioa = game_over(denboraAzkena);
            break;

        case GO_EXIT:
        default:
            running = 0;
            break;
        }
    }

    irudiAmaiera = irudiaKargatu(RESULTAUEK);
    amaieraPantailaAnimatua(irudiAmaiera, denborak, kop);

    audioTerminate();
    sgItxi();
    return 0;
}*/
