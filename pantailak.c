#include "pantailak.h"
#include "ebentoak.h"
#include "graphics.h"
#include "imagen.h"
#include "puntuazioa.h"
#include "soinua.h"
#include "text.h"

#define PANTAILA_KOP 5

int pantailaUnekoa = 0;
int jarraituIstorioa = 1;
int istorioPantailak[PANTAILA_KOP];
int puntuazioa = -1;
int pergaminoa = -1;
int bolumenaX = -1;
int finala = -1;

int infoIrekita = 0;
int audioItzalita = 0;

void istorioPantailakKargatu(void)
{
    istorioPantailak[0] = irudiaKargatu(PANTAILA_1);
    istorioPantailak[1] = irudiaKargatu(PANTAILA_2);
    istorioPantailak[2] = irudiaKargatu(PANTAILA_3);
    istorioPantailak[3] = irudiaKargatu(PANTAILA_4);
    istorioPantailak[4] = irudiaKargatu(PANTAILA_5);
    // istorioPantailak[5] = irudiaKargatu(PANTAILA_6);

    puntuazioa = irudiaKargatu(RESULTAUEK);
    bolumenaX = irudiaKargatu(VOL);
    pergaminoa = irudiaKargatu(INFO);

    for (int i = 0; i < PANTAILA_KOP; i++)
    {
        irudiaMugitu(istorioPantailak[i], -2000, -2000);
    }

    irudiaMugitu(pergaminoa, -2000, -2000);
    irudiaMugitu(bolumenaX, -2000, -2000);
    irudiaMugitu(puntuazioa, -2000, -2000);
}

void istorioHasieratu(void)
{
    pantailaUnekoa = 0;
    jarraituIstorioa = 1;
    infoIrekita = 0;
    audioItzalita = 0;
}

void istorioPantailakAskatu(void)
{
    // TODO: irudiaAskatu(...) badagoenean askatu
}

void istorioaMarraztu(void)
{
    for (int i = 0; i < PANTAILA_KOP; i++)
    {
        irudiaMugitu(istorioPantailak[i], -2000, -2000);
    }

    irudiaMugitu(pergaminoa, -2000, -2000);
    irudiaMugitu(bolumenaX, -2000, -2000);

    irudiaMugitu(istorioPantailak[pantailaUnekoa], 0, 0);

    if (pantailaUnekoa == 0)
    {
        if (infoIrekita)
        {
            irudiaMugitu(pergaminoa, 0, 0);
        }

        if (audioItzalita)
        {
            irudiaMugitu(bolumenaX, -175, 710);
        }
    }
}

int istorioaEguneratu(int ebentoa)
{
    int klikBlokeatua = 0;
    int irten = 0;

    if (ebentoa == TECLA_ESCAPE)
    {
        if (infoIrekita)
        {
            infoIrekita = 0;
        }
        else
        {
            irten = 1;
        }
    }

    if (ebentoa == TECLA_m)
    {

        audioItzalita = !audioItzalita;
        toggleMusic();
    }

    if (ebentoa != SAGU_BOTOIA_EZKERRA)
    {
        klikBlokeatua = 0;
    }

    if (!irten && ebentoa == SAGU_BOTOIA_EZKERRA && !klikBlokeatua)
    {
        klikBlokeatua = 1;
        POSIZIOA sagua = saguarenPosizioa();

        if (pantailaUnekoa == 0 && (sagua.x > 1100 && sagua.x < 1612) && (sagua.y > 710 && sagua.y < 1010))
        {
            infoIrekita = 1;
        }

        if (pantailaUnekoa == 0 && (sagua.x > -175 && sagua.x < 437) && (sagua.y > 710 && sagua.y < 1110))
        {
            audioItzalita = !audioItzalita;
            toggleMusic();
        }

        if (pantailaUnekoa == (PANTAILA_KOP - 2))
        {
            irten = 1;
        }
        if (!infoIrekita && (sagua.x > 1000 && sagua.x < 1512) && (sagua.y > 0 && sagua.y < 210))
        {
            pantailaUnekoa++;
        }
    }

    return !irten;
}

void istorioaLoop(void)
{
    istorioPantailakKargatu();
    istorioHasieratu();

    while (jarraituIstorioa)
    {
        int ebentoa = ebentuaJasoGertatuBada();

        if (ebentoa == GERTAERA_IRTEN)
        {
            jarraituIstorioa = 0;
        }
        else
        {
            jarraituIstorioa = istorioaEguneratu(ebentoa);
        }

        istorioaMarraztu();

        pantailaGarbitu();
        irudiakMarraztu();
        pantailaBerriztu();
    }

    istorioPantailakAskatu();
}
int game_over(int seg)
{

    if (finala == -1)
    {
        finala = irudiaKargatu(FINAL);
        irudiaMugitu(finala, -2000, -2000);
    }

    int amaitu = 0;
    int emaitza = GO_EXIT;

    textuaGaitu("stocky.ttf", 90);

    while (!amaitu)
    {
        int ebentua = ebentuaJasoGertatuBada();

        if (ebentua == TECLA_ESCAPE || ebentua == GERTAERA_IRTEN)
        {
            emaitza = GO_EXIT;
            amaitu = 1;
        }
        else if (ebentua == SAGU_BOTOIA_EZKERRA)
        {
            POSIZIOA p = saguarenPosizioa();

            if (p.x >= 200 && p.x <= 400 && p.y >= 450 && p.y <= 650)
            {
                emaitza = GO_HOME;
                amaitu = 1;
            }
            else if (p.x >= 900 && p.x <= 1100 && p.y >= 450 && p.y <= 650)
            {
                emaitza = GO_RETRY;
                amaitu = 1;
            }
        }

        irudiaMugitu(finala, 0, 0);

        pantailaGarbitu();
        irudiakMarraztu();

        char buf[64];
        sprintf(buf, "%d s", seg);
        textuaIdatzi(700, 110, buf);

        pantailaBerriztu();
    }

    irudiaMugitu(finala, -2000, -2000);

    return emaitza;
}