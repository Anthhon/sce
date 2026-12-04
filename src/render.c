#include <raylib.h>
#include "main.h"
#include "window.h"
#include "file.h"
#include "color.h"

// Get sidebar size accounting for maximum line index number + borders
#define UI_SIDEBAR_ABSOLUTE_SIZE ((UI_BORDER_SIZE * 2) + window->sidebar_len)

// TODO: Render line-by-line
// TODO: Line wrapping
void render_text(window_t* window, file_t* file, size_t i)
{
    DrawTextEx(window->font,
            file->text.lines[i].data,
            (Vector2){ UI_SIDEBAR_ABSOLUTE_SIZE + UI_BORDER_SIZE, UI_BORDER_SIZE + (UI_FONT_PADDING + window->font.baseSize) * i },
            UI_FONT_SIZE, 0.0f, COLOR_TEXT);
}

void render_sidebar(window_t* window)
{
    DrawRectangle(0, 0, UI_SIDEBAR_ABSOLUTE_SIZE, window->height, COLOR_SIDEBAR);
}

void render_linenumber(window_t* window, size_t i)
{
    DrawTextEx(window->font,
            TextFormat("%u", i),
            (Vector2){ UI_BORDER_SIZE, UI_BORDER_SIZE + (UI_FONT_PADDING + window->font.baseSize) * i },
            UI_FONT_SIZE, 0.0f, COLOR_TEXT);
}


void render_cursor(window_t* window, file_t* file)
{
    // Draw cursor indicator
    DrawRectangle(
            UI_SIDEBAR_ABSOLUTE_SIZE + UI_BORDER_SIZE + (window->font.recs->width * file->line_pos),
            UI_BORDER_SIZE + (UI_FONT_PADDING + window->font.baseSize) * file->file_pos ,
            window->font.recs->width,
            window->font.recs->height,
            COLOR_TEXT_SELECTED);

    // Re-draw inverted character over cursor
    DrawTextEx(window->font,
            TextFormat("%c", file->text.lines[file->file_pos].data[file->line_pos]),
            (Vector2){ UI_SIDEBAR_ABSOLUTE_SIZE + UI_BORDER_SIZE + (window->font.recs->width * file->line_pos), UI_BORDER_SIZE + (UI_FONT_PADDING + window->font.baseSize) * file->file_pos },
            UI_FONT_SIZE, 0.0f, COLOR_TEXT_INVERTED);
}
