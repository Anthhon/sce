#ifndef MODES_H_
#define MODES_H_

#include <raylib.h>
#include "color.h"

typedef enum {
    MODE_NAV,
    MODE_EDIT,

    // Metadata
    MODE_COUNT,
} editor_mode_t;

extern Color mode_color[MODE_COUNT];

#endif // MODES_H_
