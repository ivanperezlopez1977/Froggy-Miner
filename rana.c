/*
 * rana.c — movimiento y dibujo de la rana.
 */
#include <raylib.h>
#include "rana.h"
#include "niveles.h"     /* CASILLA, casillaEn, esSolida, buscarInicio */

#define GRAVEDAD      1500.0f  /* píxeles/segundo², hacia abajo */

/* Límite de velocidad de caída. Sin él, tras una caída larga la rana podría
 * avanzar más de una casilla en un solo fotograma y "saltarse" el suelo
 * (atravesarlo). Con 600 px/s a 60 FPS avanza 10 px por fotograma: menos
 * que una casilla (25), así que siempre "ve" el suelo antes de pasarlo. */
#define VEL_MAX_CAIDA 600.0f

void iniciarRana(Rana *r)
{
    Vector2 inicio = buscarInicio('P');   /* esquina de la casilla 'P' */

    /* Centrada en horizontal dentro de la casilla y apoyada en su base */
    r->pos.x   = inicio.x + (CASILLA - RANA_ANCHO) / 2.0f;
    r->pos.y   = inicio.y + CASILLA - RANA_ALTO;
    r->velY    = 0;
    r->enSuelo = false;
}

/* ¿Hay algo sólido justo debajo de los pies? Mira los dos extremos de la
 * rana (izquierdo y derecho), porque puede estar a medias entre dos casillas */
static bool sueloBajo(const Rana *r, int *filaSuelo)
{
    float pies = r->pos.y + RANA_ALTO;          /* y de la base de la rana */
    int   fila = (int)(pies / CASILLA);         /* píxeles → casilla      */

    int colIzq = (int)((r->pos.x + 1) / CASILLA);
    int colDer = (int)((r->pos.x + RANA_ANCHO - 1) / CASILLA);

    if (esSolida(casillaEn(fila, colIzq)) || esSolida(casillaEn(fila, colDer)))
    {
        *filaSuelo = fila;     /* devolvemos un segundo resultado por puntero */
        return true;
    }
    return false;
}

void moverRana(Rana *r, float dt)
{
    /* 1. Gravedad: la velocidad crece hacia abajo, con un tope */
    r->velY += GRAVEDAD * dt;
    if (r->velY > VEL_MAX_CAIDA)
        r->velY = VEL_MAX_CAIDA;

    /* 2. Mover */
    r->pos.y += r->velY * dt;

    /* 3. ¿Ha llegado al suelo? Solo cuenta si está cayendo (velY >= 0):
     *    si sube, atraviesa las plataformas por debajo, como en el original */
    int filaSuelo;
    if (r->velY >= 0 && sueloBajo(r, &filaSuelo))
    {
        r->pos.y   = filaSuelo * CASILLA - RANA_ALTO;   /* justo encima */
        r->velY    = 0;
        r->enSuelo = true;
    }
    else
    {
        r->enSuelo = false;
    }
}

void dibujarRana(const Rana *r)
{
    DrawRectangle((int)r->pos.x, (int)r->pos.y, RANA_ANCHO, RANA_ALTO, GREEN);
}
