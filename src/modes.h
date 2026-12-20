#ifndef MODES_H_
#define MODES_H_

#include <raylib.h>
#include "color.h"

typedef enum {
    NAVIGATE = 0,
    EDIT,
    MODES_SIZE,
} mode_t;

extern Color mode_color[MODES_SIZE];

#endif // MODES_H_
