#ifndef TANKE_H
#define TANKE_H

// Tanque struct para controlar su estado
typedef struct
{
    int irudiId;
    int x, y;
    int abiadura; // velocidad
} Tanke;

void tankeHasieratu(Tanke *t, int irudiId, int y, int abiadura);
void tankeEguneratu(Tanke *t, int pantailaW);
void tankeDibujatu(Tanke *t);
int tankeKolisioa(Tanke *t, int px, int py, int pw, int ph);


#endif
