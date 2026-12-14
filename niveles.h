#ifndef NIVELES_H
#define NIVELES_H

#include <stdbool.h>
#include <raylib.h>      /* para Vector2 */

#define COLS     32
#define FILAS    16
#define CASILLA  25
#define MARCADOR 50
#define ANCHO    (COLS * CASILLA)
#define ALTO     (FILAS * CASILLA + MARCADOR)

void    dibujarNivel(void);
char    casillaEn(int fila, int col);   /* qué hay en esa casilla             */
bool    esSolida(char c);               /* ¿se puede pisar?                    */
Vector2 buscarInicio(char marca);       /* posición en píxeles de 'P', 'E'...  */

#endif
