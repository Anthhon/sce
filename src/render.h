#ifndef RENDER_H_
#define RENDER_H_

#include "window.h"
#include "file.h"

// Get sidebar size accounting for maximum line index number + borders
#define UI_SIDEBAR_ABSOLUTE_SIZE ((UI_BORDER_SIZE * 2) + window->sidebar_len)

void render_content_limit(window_t* window, file_t* file);
void render_position_bar(window_t* window, file_t* file);
void render_file_content(window_t* window, file_t* file);
void render_cursor(window_t* window, file_t* file);

#endif // RENDER_H_
