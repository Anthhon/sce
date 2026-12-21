#ifndef INPUT_H_
#define INPUT_H_

#include "window.h"
#include "action.h"
#include "file.h"

#define REPEAT_DELAY 0.45f
#define REPEAT_STEP  0.025f

void input_check(window_t* window, file_t* file);

#endif // INPUT_H_
