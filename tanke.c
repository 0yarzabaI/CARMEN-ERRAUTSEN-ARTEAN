#include "tanke.h"
#include "imagen.h"

// Inicializa el tanque
void tankeHasieratu(Tanke *t, int irudiId, int y, int abiadura)
{
    t->irudiId = irudiId;
    t->x = -2000; // fuera de la pantalla al inicio
    t->y = y;
    t->abiadura = abiadura;
}

// Actualiza la posición del tanque
void tankeEguneratu(Tanke *t, int pantailaW)
{
    t->x += t->abiadura; // Mueve el tanque a la derecha

    // Si el tanque sale de la pantalla, se reinicia
    if (t->x > pantailaW)
    {
        t->x = -2500; // Reiniciar a la izquierda de la pantalla
    }
}

void tankeDibujatu(Tanke *t)
{
    irudiaMugitu(t->irudiId, t->x, t->y);
}
int tankeKolisioa(Tanke *t, int px, int py, int pw, int ph)
{

    int tankW = 185;
    int tankH = 185;

    if (t->x < px + pw && t->x + tankW > px && t->y < py + ph && t->y + tankH > py)
    {
        return 1;
    }
    return 0;
}
