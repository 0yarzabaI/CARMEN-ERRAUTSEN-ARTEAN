#ifndef PUNTUAZIOA_H
#define PUNTUAZIOA_H

#include "graphics.h"
#include "puntuazioa.h"
#include <limits.h>
#include <stdio.h>

#define RESULTAUEK "./img/fondo.resultados.bmp"

void fitxategiaSortu(const char *izena);
void denboraIdatzi(const char *izena, int denbora);
int denborakIrakurriArrayra(const char *izena, int denborak[], int max);
void top3DenborakAurkitu(int denborak[], int kop, int top3[3]);
void top3PantailanMarraztu(int denborak[], int kop);
void amaieraPantailaAnimatua(int irudiId, int denborak[], int kop);
int denboraGordeEtaKargatu(const char *izena, int denboraAzkena, int denborak[], int max);

#endif
