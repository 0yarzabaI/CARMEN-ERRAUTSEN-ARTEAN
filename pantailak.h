#ifndef PANTAILAK_H
#define PANTAILAK_H

#define GO_HOME   1
#define GO_RETRY  2
#define GO_EXIT   3



#define PANTAILA_1 "./img/1_Bat.bmp"
#define PANTAILA_2 "./img/2_biondo.bmp"
#define PANTAILA_3 "./img/3_hiruondo.bmp"
#define PANTAILA_4 "./img/4_lau.bmp"
#define PANTAILA_5 "./img/5_bostondo.bmp"
//#define PANTAILA_6 "./img/6_sei.bmp"
#define INFO "./img/info.bmp"
#define VOL "./img/volumen_desactivado.bmp"

#define AUDIOA "./sound/Adventure.wav"
#define FINAL "./img/Final.bmp"

void istorioPantailakKargatu(void);
void istorioPantailakAskatu(void);
void istorioaMarraztu(void);
int istorioaEguneratu(int ebentoa);
void istorioaLoop(void);
int game_over(int seg);



#endif
