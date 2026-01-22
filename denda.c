#include "ebentoak.h"
#include "game.h"
#include "imagen.h"
#include "text.h"

#define BIZITZA_MAX 10
#define ABIADURA_MIN 4

void dendaErakutsi(int dendaid)
{
    irudiaMugitu(dendaid, 0, 0);
}
void dendaItxi(int dendaid)
{
    irudiaMugitu(dendaid, -2000, -2000);
}

void erosketa(int *dirua, int ebento, int *salto, int *bizitza, int *eskudo, int *player_v, int *bomba_v, int *bota,
              int *tipula, int *letxuga, int *piperra)
{
    if (ebento == TECLA_1)
    {
        if (*dirua >= 50 && *salto == 0)
        {
            *salto = 1;
            *dirua -= 50;
            (*bota)++;
        }
        return;
    }
    if (ebento == TECLA_2)
    {
        if (*dirua >= 30)
        {
            if (*bizitza < BIZITZA_MAX)
            {
                (*bizitza)++;
            }
            *bomba_v += 5;
            *dirua -= 30;
            (*tipula)++;
        }
        return;
    }

    if (ebento == TECLA_3)
    {
        if (*dirua >= 20)
        {
            (*player_v)++;
            *dirua -= 20;
            (*piperra)++;
        }
        return;
    }
    if (ebento == TECLA_4)
    {
        if (*dirua >= 30)
        {
            (*eskudo)++; // TIPULA = ESKUDOA
            (*player_v)-=3;

            if (*player_v < ABIADURA_MIN)
            {
                *player_v = ABIADURA_MIN;
            }

            *dirua -= 30;
        }
        return;
    }
}
