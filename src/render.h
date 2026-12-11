#ifndef RENDER_H_
#define RENDER_H_

#include "window.h"
#include "file.h"

void render_text(window_t* window, file_t* file, size_t i);
void render_sidebar(window_t* window);
void render_linenumber(window_t* window, file_t* file, size_t i);
void render_cursor(window_t* window, file_t* file);

#endif // RENDER_H_
