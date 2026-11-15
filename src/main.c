#include <stdint.h>
#include "raylib.h"
#include "window.h"
#include "color.h"

#define TEXT_SIZE 48
#define TEXT_HALF TEXT_SIZE / 2.f

int main(void)
{
    SetConfigFlags(window.flags);
    InitWindow(window.width, window.height, window.name);
    SetTargetFPS(window.fps);

    while (!WindowShouldClose())
    {

        BeginDrawing();
        {
            ClearBackground(COLOR_BACKGROUND);

            DrawText(window.name, GetScreenWidth() / 2.f - TEXT_HALF, GetScreenHeight() / 2.f - TEXT_HALF, TEXT_SIZE, COLOR_TEXT);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
