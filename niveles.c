/*
 * niveles.c — datos de los niveles y cómo se dibujan.
 */
#include <raylib.h>      /* DrawRectangle, colores...                    */
#include "niveles.h"     /* COLS, FILAS, CASILLA y la declaración de      */
                         /* dibujarNivel: el compilador comprueba que la  */
                         /* definición de abajo coincide con la promesa   */

/*  #  muro/suelo     ~  se desmorona    >  cinta transportadora
    ^  pinchos        K  llave           S  salida
    P  inicio de la rana                 E  inicio de un enemigo
    .  vacío
 *
 * static: NIVEL_1 solo es visible dentro de este archivo.
 * main.c no puede tocarlo directamente (como un "private" de C#). */
static const char *NIVEL_1[FILAS] = {
    "################################",
    "#..............K...............#",
    "#..............................#",
    "#....K.................K.......#",
    "#...######.........######......#",
    "#..............................#",
    "#.........~~~~~~~~.............#",
    "#..............................#",
    "#######...............#####....#",
    "#..............................#",
    "#..........>>>>>>>>............#",
    "#..............................#",
    "#....####..............E.......#",
    "#..............................#",
    "#.P............^^.............S#",
    "################################",
};

void dibujarNivel(void)
{
    for (int f = 0; f < FILAS; f++)
    {
        for (int c = 0; c < COLS; c++)
        {
            int x = c * CASILLA;
            int y = f * CASILLA;

            switch (NIVEL_1[f][c])          /* un char: se compara con '...' */
            {
                case '#':   /* muro / suelo */
                    DrawRectangle(x, y, CASILLA, CASILLA, BROWN);
                    break;

                case '~':   /* se desmorona: más fina y de otro color */
                    DrawRectangle(x, y, CASILLA, CASILLA / 3, ORANGE);
                    break;

                case '>':   /* cinta transportadora */
                    DrawRectangle(x, y, CASILLA, CASILLA / 3, GRAY);
                    break;

                case '^':   /* pinchos: un triángulo (vértices en sentido antihorario) */
                    DrawTriangle((Vector2){ x + CASILLA / 2.0f, y + CASILLA / 3.0f },
                                 (Vector2){ x,                  y + CASILLA },
                                 (Vector2){ x + CASILLA,        y + CASILLA },
                                 RED);
                    break;

                case 'K':   /* llave */
                    DrawCircle(x + CASILLA / 2, y + CASILLA / 2, CASILLA / 4.0f, GOLD);
                    break;

                case 'S':   /* salida */
                    DrawRectangleLines(x, y, CASILLA, CASILLA, SKYBLUE);
                    break;

                default:    /* '.', 'P', 'E': vacío o posiciones de inicio */
                    break;
            }
        }
    }
}

char casillaEn(int fila, int col)
{
    /* Fuera del mapa cuenta como muro: así nada se escapa de la pantalla
       y nunca leemos fuera del array (eso sería comportamiento indefinido) */
    if (fila < 0 || fila >= FILAS || col < 0 || col >= COLS)
        return '#';
    return NIVEL_1[fila][col];
}

bool esSolida(char c)
{
    return c == '#' || c == '~' || c == '>';
}

Vector2 buscarInicio(char marca)
{
    for (int f = 0; f < FILAS; f++){
        for (int c = 0; c < COLS; c++){
            if (NIVEL_1[f][c] == marca) {
                return (Vector2){ c * CASILLA, f * CASILLA };
            }
        }
    }
    return (Vector2){ 0, 0 };   /* no encontrada */
}