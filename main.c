#include "jokua.h"
#include "graphics.h"
#include "imagen.h"
#include "lib/istoria/pantailak.h"
#include "lib/istoria/puntuazioa.h"
#include "lib/jolasa/game.h"
#include "soinua.h"
#include <SDL.h>
#include <stdio.h>

int main(int argc, char *str[])
{
    int ondo=jokua();
    if(ondo!=0)
    {
        printf("EROROROR");
    }

    return 0;
}