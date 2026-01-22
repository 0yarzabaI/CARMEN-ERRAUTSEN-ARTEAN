#include "game.h"

#include "ebentoak.h"
#include "erorketa.h"
#include "graphics.h"
#include "imagen.h"
#include "player.h"
#include "text.h"

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void denaEzkutatu(int fondoid, int playerid[4], int bihotza[3],
                  ErorketaSistema *bonbak, ErorketaSistema *txatarra,
                  int txatarraIkonoa)
{
    
    irudiaMugitu(fondoid, -2000, -2000);

 
    for (int i = 0; i < 4; i++)
        irudiaMugitu(playerid[i], -2000, -2000);


    for (int i = 0; i < 3; i++)
        irudiaMugitu(bihotza[i], -2000, -2000);


    irudiaMugitu(txatarraIkonoa, -2000, -2000);


    for (int i = 0; i < bonbak->max; i++)
        if (bonbak->objektuak[i].aktibo)
            irudiaMugitu(bonbak->objektuak[i].irudiId, -2000, -2000);

    for (int i = 0; i < txatarra->max; i++)
        if (txatarra->objektuak[i].aktibo)
            irudiaMugitu(txatarra->objektuak[i].irudiId, -2000, -2000);
}