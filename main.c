/*
 * Froggy Miner
 *
 * Compilar (todos los .c de la carpeta):
 *   gcc -Wall -Wextra *.c -o froggy_miner.exe -lraylib -lopengl32 -lgdi32 -lwinmm
 */
#include <raylib.h>
#include "niveles.h"     /* ANCHO, ALTO, MARCADOR y dibujarNivel() */
#include "rana.h"        /* Rana y sus funciones                   */

int main(void)
{
    InitWindow(ANCHO, ALTO, "Froggy Miner");
    SetTargetFPS(60);

    Rana rana;
    iniciarRana(&rana);

    while (!WindowShouldClose())
    {
        /* 1. Lógica */
        float dt = GetFrameTime();
        moverRana(&rana, dt);

        /* 2. Dibujo */
        BeginDrawing();
        ClearBackground(BLACK);

        dibujarNivel();
        dibujarRana(&rana);

        DrawText("Froggy Miner", 10, ALTO - MARCADOR + 15, 20, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
