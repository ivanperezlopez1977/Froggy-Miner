#include <raylib.h>
#include "niveles.h"     /* ANCHO, ALTO, MARCADOR y dibujarNivel() */

int main(void)
{
    InitWindow(ANCHO, ALTO, "Froggy Miner");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        dibujarNivel();

        DrawText("Froggy Miner", 10, ALTO - MARCADOR + 15, 20, WHITE);

        EndDrawing();    /* aquí raylib atiende a Windows: sin esto, "No responde" */
    }

    CloseWindow();
    return 0;
}