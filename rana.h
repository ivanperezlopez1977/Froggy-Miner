/*
 * rana.h — la protagonista de Froggy Miner.
 */
#ifndef RANA_H
#define RANA_H

#include <stdbool.h>
#include <raylib.h>

#define RANA_ANCHO 20
#define RANA_ALTO  25

typedef struct
{
    Vector2 pos;       /* esquina superior izquierda, en píxeles     */
    float   velY;      /* velocidad vertical; positiva = hacia abajo */
    bool    enSuelo;
} Rana;

/* Las que MODIFICAN la rana reciben Rana*; la que solo la mira, const Rana* */
void iniciarRana(Rana *r);
void moverRana(Rana *r, float dt);
void dibujarRana(const Rana *r);

#endif
