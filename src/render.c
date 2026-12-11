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
            file->text.lines[file->upper_row + i].data,
            (Vector2){ UI_SIDEBAR_ABSOLUTE_SIZE + UI_BORDER_SIZE, UI_BORDER_SIZE + (UI_FONT_SIZE + UI_FONT_PADDING) * i },
            UI_FONT_SIZE, 0.0f, COLOR_TEXT);
}

void render_sidebar(window_t* window)
{
    DrawRectangle(0, 0, UI_SIDEBAR_ABSOLUTE_SIZE, window->height, COLOR_SIDEBAR);
}

void render_linenumber(window_t* window, file_t* file, size_t i)
{
    DrawTextEx(window->font,
            TextFormat("%zu", file->upper_row + i),
            (Vector2){ UI_BORDER_SIZE, UI_BORDER_SIZE + (UI_FONT_PADDING + UI_FONT_SIZE) * i },
            UI_FONT_SIZE, 0.0f, COLOR_TEXT);
}

void render_cursor(window_t* window, file_t* file)
{
    // Solves text misalign from special characters
    const char* s = file->text.lines[file->cursor_row].data;
    size_t col = 0;

    for (size_t i = 0; i < file->cursor_col; ++i) {
        col += ((unsigned char)s[i] & 0xC0) != 0x80;
    }

    // Draw cursor indicator
    float char_w = MeasureTextEx(window->font, "C", UI_FONT_SIZE, 0.0f).x;
    float char_h = UI_FONT_SIZE;

    size_t screen_row = file->cursor_row - file->upper_row;
    float x = UI_SIDEBAR_ABSOLUTE_SIZE + UI_BORDER_SIZE + (char_w * col);
    float y = UI_BORDER_SIZE + (UI_FONT_SIZE + UI_FONT_PADDING) * screen_row;
    DrawRectangle(x, y, char_w, char_h, COLOR_TEXT_SELECTED);

    // Re-draw inverted character over cursor
    if (file->cursor_col < file->text.lines[file->cursor_row].used) {
        int size = 0;
        int cp = GetCodepointNext(s + file->cursor_col, &size);
        DrawTextCodepoint(window->font, cp, (Vector2){ x, y }, UI_FONT_SIZE, COLOR_TEXT_INVERTED);
    }
}
