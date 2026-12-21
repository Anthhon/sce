#include <raylib.h>
#include "action.h"

// '.shifted = true' is used to binds that need to be pressed with shift key to work
const binding_t bindings[MODE_COUNT][ACT_COUNT] = {
    [MODE_NAV] = {
        [ACT_EXIT]           = {{ KEY_ESCAPE                     }, .shifted = false },
        [ACT_DELETE]         = {{ KEY_DELETE, KEY_X              }, .shifted = false },
        [ACT_LEFT]           = {{ KEY_LEFT, KEY_H, KEY_BACKSPACE }, .shifted = false },
        [ACT_RIGHT]          = {{ KEY_RIGHT, KEY_L, KEY_SPACE    }, .shifted = false },
        [ACT_UP]             = {{ KEY_UP, KEY_K                  }, .shifted = false },
        [ACT_DOWN]           = {{ KEY_DOWN, KEY_J, KEY_ENTER     }, .shifted = false },
        [ACT_LINE_START]     = {{ KEY_ZERO                       }, .shifted = false },
        [ACT_LINE_END]       = {{ KEY_FOUR                       }, .shifted = true  },
        [ACT_FILE_END]       = {{ KEY_G                          }, .shifted = true  },
        [ACT_FILE_START]     = {{ KEY_G                          }, .shifted = false },
        [ACT_INSERT]         = {{ KEY_I                          }, .shifted = false },
        [ACT_APPEND]         = {{ KEY_A                          }, .shifted = false },
        [ACT_NEW_LINE_ABOVE] = {{ KEY_O                          }, .shifted = true  },
        [ACT_NEW_LINE_BELOW] = {{ KEY_O                          }, .shifted = false },
    },
    [MODE_EDIT] = {
        [ACT_ESCAPE_MODE] = {{ KEY_ESCAPE    }, .shifted = false },
        [ACT_BACKSPACE]   = {{ KEY_BACKSPACE }, .shifted = false },
        [ACT_DELETE]      = {{ KEY_DELETE    }, .shifted = false },
        [ACT_LEFT]        = {{ KEY_LEFT      }, .shifted = false },
        [ACT_RIGHT]       = {{ KEY_RIGHT     }, .shifted = false },
        [ACT_UP]          = {{ KEY_UP        }, .shifted = false },
        [ACT_DOWN]        = {{ KEY_DOWN      }, .shifted = false },
        [ACT_SPACE]       = {{ KEY_SPACE     }, .shifted = false },
        [ACT_ENTER]       = {{ KEY_ENTER     }, .shifted = false },
    },
};

// Track pressed, down and hold for each action
action_state_t actions[ACT_COUNT];
