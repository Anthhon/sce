#ifndef ACTION_H_
#define ACTION_H_

#include "modes.h"

#define MAX_BINDS 4

typedef struct {
    int keys[MAX_BINDS];
    bool shifted;
} binding_t;

typedef enum {
    // Navigation related
    ACT_LEFT, ACT_RIGHT, ACT_UP, ACT_DOWN,
    ACT_LINE_START, ACT_LINE_END,
    ACT_FILE_START, ACT_FILE_END,

    // Start editing
    ACT_INSERT, ACT_APPEND,
    ACT_NEW_LINE_ABOVE, ACT_NEW_LINE_BELOW,

    // Special actions
    ACT_EXIT, ACT_ESCAPE_MODE,
    ACT_BACKSPACE, ACT_DELETE,
    ACT_SPACE, ACT_ENTER,

    // Metadata
    ACT_COUNT,
} action_t;

typedef struct {
    bool is_pressed;
    bool is_down;
    bool is_holding;
    bool is_negated;

    // Track when is holding an action key
    float hold_timer;
} action_state_t;

extern const binding_t bindings[MODE_COUNT][ACT_COUNT];
extern action_state_t actions[ACT_COUNT];

#endif // ACTION_H_
