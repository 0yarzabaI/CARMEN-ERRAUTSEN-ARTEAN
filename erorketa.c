#include "erorketa.h"
#include "imagen.h"
#include <stdlib.h>

static int aabb(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh)
{
    return (ax < bx + bw) && (ax + aw > bx) && (ay < by + bh) && (ay + ah > by);
}

int erorketaHasieratu(ErorketaSistema *s, int maxObj, const char *irudia, int w, int h, int offx, int offy)
{
    s->objektuak = (ErorketaObjektua *)calloc(maxObj, sizeof(ErorketaObjektua));
    if (!s->objektuak)
    {
        return 0;
    }

    s->max = maxObj;

    for (int i = 0; i < s->max; i++)
    {
        s->objektuak[i].irudiId = irudiaKargatu((char *)irudia);
        if (s->objektuak[i].irudiId == -1)
        {
            for (int j = 0; j < i; j++)
            {
                irudiaKendu(s->objektuak[j].irudiId);
            }

            free(s->objektuak);
            s->objektuak = NULL;
            s->max = 0;
            return 0;
        }

        s->objektuak[i].w = w;
        s->objektuak[i].h = h;
        s->objektuak[i].offx = offx;
        s->objektuak[i].offy = offy;
        s->objektuak[i].aktibo = 0;
    }

    return 1;
}

int erorketaSortu(ErorketaSistema *s, int x, int y, int vy)
{
    for (int i = 0; i < s->max; i++)
    {
        if (!s->objektuak[i].aktibo)
        {
            s->objektuak[i].aktibo = 1;
            s->objektuak[i].x = x;
            s->objektuak[i].y = y;
            s->objektuak[i].vy = vy;
            return 1;
        }
    }
    return 0;
}

void erorketaEguneratu(ErorketaSistema *s, int pantailaAltuera)
{
    for (int i = 0; i < s->max; i++)
    {
        if (s->objektuak[i].aktibo)
        {
            s->objektuak[i].y += s->objektuak[i].vy;

            if (s->objektuak[i].y > pantailaAltuera + s->objektuak[i].h)
            {
                s->objektuak[i].aktibo = 0;
            }
        }
    }
}

void erorketaMarraztu(ErorketaSistema *s)
{
    for (int i = 0; i < s->max; i++)
    {
        if (s->objektuak[i].aktibo)
        {
            irudiaMugitu(s->objektuak[i].irudiId, s->objektuak[i].x, s->objektuak[i].y);
        }
        else
        {
            irudiaMugitu(s->objektuak[i].irudiId, -2000, -2000);
        }
    }
}

void erorketaEzkutatuGuztiak(ErorketaSistema *s)
{
    for (int i = 0; i < s->max; i++)
    {
        irudiaMugitu(s->objektuak[i].irudiId, -2000, -2000);
    }
}

int erorketaKolisione(ErorketaSistema *s, int px, int py, int pw, int ph)
{
    for (int i = 0; i < s->max; i++)
    {
        if (s->objektuak[i].aktibo)
        {
            int bx = s->objektuak[i].x + s->objektuak[i].offx;
            int by = s->objektuak[i].y + s->objektuak[i].offy;

            int bw = s->objektuak[i].w - 2 * s->objektuak[i].offx;
            int bh = s->objektuak[i].h - 2 * s->objektuak[i].offy;

            if (bw < 1)
            {
                bw = 1;
            }
            if (bh < 1)
            {
                bh = 1;
            }

            if (aabb(bx, by, bw, bh, px, py, pw, ph))
            {
                s->objektuak[i].aktibo = 0;
                return 1;
            }
        }
    }
    return 0;
}

void erorketaItxi(ErorketaSistema *s)
{
    if (!s || !s->objektuak)
    {
        return;
    }

    for (int i = 0; i < s->max; i++)
    {
        irudiaKendu(s->objektuak[i].irudiId);
    }

    free(s->objektuak);
    s->objektuak = NULL;
    s->max = 0;
}
