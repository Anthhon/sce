#include <raylib.h>
#include "window.h"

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
