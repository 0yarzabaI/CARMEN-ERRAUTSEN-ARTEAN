
#ifndef PLAYER_H
#define PLAYER_H

typedef struct {
    int x, y;
    int w, h;
    int abiadura;
    int bizitza;
    int salta;
    int velocidadY;        // Nueva: velocidad vertical para el salto
    int enSuelo;           // Nueva: indica si está en el suelo
    int ultimaDireccion;   // Nueva: 1 = derecha, -1 = izquierda, 0 = sin movimiento
} Player;

void playerInit(Player *p, int x, int y, int w, int h, int abiadura, int bizitza);
void playerMugitu(Player *p, int ebentu, int pantailaW, int pantailaH, int botas);
void jokalariYPosizioEguneratu(Player *p, int gravedad);

void playerAnimatu_eskubi(int *frameCounter, int *spriteActual, int playerid[2], int x, int y);
void playerAnimatu_ezker(int *frameCounter, int *spriteActual, int playerid[2], int x, int y);
void playerAnimatu_salto(int *frameCounter, int *spriteActual, int playerid[4], int x, int y);

#endif