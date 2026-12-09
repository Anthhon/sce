#include <raylib.h>
#include "window.h"
#include "file.h"

window_t window = {
    .name = "sce",

    .width = 800,
    .height = 600,

    .fps = 60,
    .flags = (FLAG_WINDOW_MAXIMIZED |
              FLAG_WINDOW_RESIZABLE |
              FLAG_MSAA_4X_HINT     |
              FLAG_VSYNC_HINT),
};

void window_update_sidebar_size(window_t* window, file_t* file)
{
    window->sidebar_len = MeasureTextEx(window->font, TextFormat("%zu", file->text.used), window->font.baseSize, 0.0f).x;
}
