#include "player.h"
#include "ebentoak.h"
#include "imagen.h"

void playerInit(Player *p, int x, int y, int w, int h, int abiadura, int bizitza)
{
    p->x = x;
    p->y = y;
    p->w = w;
    p->h = h;
    p->abiadura = abiadura;
    p->bizitza = bizitza;
    p->salta = 0;  // Cambiado a 0 inicialmente
    p->velocidadY = 0;  // Nueva variable para la velocidad vertical
    p->enSuelo = 1;     // Nueva variable para saber si está en el suelo
}

void playerMugitu(Player *p, int ebentu, int pantailaW, int pantailaH, int botas)
{
    int suelo = 620;
    
    // Movimiento horizontal
    if (ebentu == TECLA_RIGHT)
    {
        p->x += p->abiadura;
        p->ultimaDireccion = 1; // Derecha
    }
    else if (ebentu == TECLA_LEFT)
    {
        p->x -= p->abiadura;
        p->ultimaDireccion = -1; // Izquierda
    }

    // Salto - solo si está en el suelo
    if (ebentu == TECLA_UP && p->enSuelo)
    {
        p->velocidadY = -20;  // Velocidad inicial del salto (negativa = hacia arriba)
        p->enSuelo = 0;
        p->salta = 1;
    }

    // Aplicar gravedad
    if (!p->enSuelo)
    {
        p->velocidadY += 1;  // Gravedad (aumenta la velocidad hacia abajo)
        p->y += p->velocidadY;
    }

    // Verificar si toca el suelo
    if (p->y >= suelo)
    {
        p->y = suelo;
        p->velocidadY = 0;
        p->enSuelo = 1;
        p->salta = 0;
    }

    // Límites de la pantalla
    if (p->x < 0)
    {
        p->x = 0;
    }
    if (p->x > pantailaW - p->w)
    {
        p->x = pantailaW - p->w;
    }
    if (p->y < 0)
    {
        p->y = 0;
        p->velocidadY = 0;
    }
}

void jokalariYPosizioEguneratu(Player *p, int gravedad)
{
    if (p->salta == 0)
    {
        p->y += gravedad;
    }
}

void playerAnimatu_ezker(int *frameCounter, int *spriteActual, int playerid[2], int x, int y)
{
    (*frameCounter)++;

    if (*frameCounter >= 2)
    {
        *frameCounter = 0;
        irudiaMugitu(playerid[*spriteActual], -2000, -2000);
        *spriteActual = (*spriteActual + 1) % 2;
    }

    irudiaMugitu(playerid[*spriteActual], x, y);
}

void playerAnimatu_eskubi(int *frameCounter, int *spriteActual, int playerid[2], int x, int y)
{
    (*frameCounter)++;

    if (*frameCounter >= 2)
    {
        *frameCounter = 0;
        irudiaMugitu(playerid[*spriteActual], -2000, -2000);
        *spriteActual = (*spriteActual + 1) % 2;
    }

    irudiaMugitu(playerid[*spriteActual], x, y);
}