#ifndef WINDOW_H_
#define WINDOW_H_

#include <stdio.h>
#include <stdint.h>
#include <raylib.h>
#include "file.h"

typedef struct {
    const char* name;
    uint16_t width;
    uint16_t height;
    uint16_t fps;
    bool is_closed;
    
    Font font;
    int flags;

    int sidebar_len;
} window_t;

extern window_t window; // Defines all window properties

void window_update_sidebar_size(window_t* window, file_t* file);

#endif // WINDOW_H_
