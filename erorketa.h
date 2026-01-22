#ifndef ERORKETA_H
#define ERORKETA_H

typedef struct
{
    int irudiId;
    int x, y;
    int vy;
    int w, h;
    int aktibo;
    int offx, offy; // kolisioaren offset-a
} ErorketaObjektua;

typedef struct
{
    ErorketaObjektua *objektuak;
    int max;
} ErorketaSistema;

#define BOMBA_OFFX 0
#define BOMBA_OFFY 0

#define TXATARRA_OFFX 20
#define TXATARRA_OFFY 20

// Hasieratu sistema (irudi bakarra objektu guztientzat)
int erorketaHasieratu(ErorketaSistema *s, int maxObj, const char *irudia, int w, int h, int offx, int offy);

// Objektu bat sortu (goitik erortzen)
int erorketaSortu(ErorketaSistema *s, int x, int y, int vy);

// Eguneratu posizioak
void erorketaEguneratu(ErorketaSistema *s, int pantailaAltuera);

// Marraztu objektuak
void erorketaMarraztu(ErorketaSistema *s);

// Objektu guztiak ezkutatu
void erorketaEzkutatuGuztiak(ErorketaSistema *s);

// Kolisioa jokalariarekin
int erorketaKolisione(ErorketaSistema *s, int px, int py, int pw, int ph);

// Sistema itxi
void erorketaItxi(ErorketaSistema *s);

#endif