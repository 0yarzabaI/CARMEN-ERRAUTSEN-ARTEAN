#include "puntuazioa.h"
#include "ebentoak.h"
#include "graphics.h"
#include "imagen.h"
#include "text.h"
#include <limits.h>
#include <stdio.h>

#define MAX_DENBORAK 1000

void fitxategiaSortu(const char *izena)
{
    FILE *f = fopen(izena, "a");
    if (f != NULL)
    {
        fclose(f);
    }
}

void denboraIdatzi(const char *izena, int denbora)
{
    FILE *f = fopen(izena, "a");
    if (f == NULL)
    {
        return;
    }

    fprintf(f, "%d\n", denbora);
    fclose(f);
}

int denborakIrakurriArrayra(const char *izena, int denborak[], int max)
{
    FILE *f = fopen(izena, "r");
    if (f == NULL)
    {
        return 0;
    }

    int kop = 0;
    while (kop < max && fscanf(f, "%d", &denborak[kop]) == 1)
    {
        kop++;
    }

    fclose(f);
    return kop;
}

void top3DenborakAurkitu(int denborak[], int kop, int top3[3])
{
    top3[0] = 0;
    top3[1] = 0;
    top3[2] = 0;

    for (int i = 0; i < kop; i++)
    {
        int t = denborak[i];
        if (t <= 0)
            continue;

        if (t > top3[0])
        {
            top3[2] = top3[1];
            top3[1] = top3[0];
            top3[0] = t;
        }
        else if (t > top3[1])
        {
            top3[2] = top3[1];
            top3[1] = t;
        }
        else if (t > top3[2])
        {
            top3[2] = t;
        }
    }
}


void top3PantailanMarraztu(int denborak[], int kop)
{
    int top3[3];
    top3DenborakAurkitu(denborak, kop, top3);

    textuaGaitu("stocky.ttf", 220);

    char buf[64];
    sprintf(buf, " %d", top3[0]);
    textuaIdatzi(50, 375, buf);
    char buf2[64];
    sprintf(buf2, " %d", top3[1]);
    textuaIdatzi(510, 375, buf2);
    char buf3[64];
    sprintf(buf3, " %d", top3[2]);
    textuaIdatzi(1010, 375, buf3);
}

int denboraGordeEtaKargatu(const char *izena, int denboraAzkena, int denborak[], int max)
{
    fitxategiaSortu(izena);

    denboraIdatzi(izena, denboraAzkena);

    return denborakIrakurriArrayra(izena, denborak, max);
}

void amaieraPantailaAnimatua(int irudiId, int denborak[], int kop)
{
    kop = denborakIrakurriArrayra("denborak.txt", denborak, MAX_DENBORAK);

    int amaitu = 0;
    int ebentua = -1;
    while (!amaitu)
    {
        ebentua = ebentuaJasoGertatuBada();
        if (ebentua == TECLA_ESCAPE)
        {
            amaitu = 1;
        }

        irudiaMugitu(irudiId, 0, 0);

        pantailaGarbitu();
        irudiakMarraztu();
        top3PantailanMarraztu(denborak, kop);
        pantailaBerriztu();
    }
}
