#include <raylib.h>

/* Ventana */
#define ANCHO 800
#define ALTO  600

static void dibujarNivel()
{

}

int main(void)
{
    InitWindow(ANCHO, ALTO, "Froggy Miner");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {

    }
        
    CloseWindow();
    return 0;
}