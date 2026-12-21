#include <raylib.h>
#include "log.h"
#include "main.h"
#include "render.h"
#include "window.h"
#include "modes.h"
#include "file.h"
#include "color.h"

void render_content_limit(window_t* window, file_t* file)
{
    if ((file->upper_row + file->visible_rows) == file->text.used) {
        size_t row_size = UI_FONT_SIZE + UI_FONT_PADDING;
        size_t line_y = UI_BORDER_SIZE + (row_size * file->visible_rows) + UI_CONTENT_LIMIT_PADDING;

        DrawLineEx((Vector2){ .x = UI_BORDER_SIZE, .y = line_y }, (Vector2) { .x = UI_BORDER_SIZE + window->sidebar_len, .y = line_y },
                1.0f, HEX2CLR(0xFFFFFFFF));
    }
}

void render_position_bar(window_t* window, file_t* file)
{
    float file_pos_percentage = (float)file->cursor_row / (file->text.used - 1);
    float file_pos_width = window->width * file_pos_percentage;
    Color bar_mode_color = mode_color[file->mode];

    DrawRectangle(0, window->height - UI_POSITION_BAR_HEIGHT, file_pos_width, UI_POSITION_BAR_HEIGHT, bar_mode_color);
}

// TODO: Line wrapping
void render_file_content(window_t* window, file_t* file)
{
    DrawRectangle(0, 0, UI_SIDEBAR_ABSOLUTE_SIZE, window->height, COLOR_SIDEBAR);

    // Render text content
    const float char_w = MeasureTextEx(window->font, "C", UI_FONT_SIZE, 0.0f).x;
    const size_t remaining_rows = file->text.used - file->upper_row;
    file->rows_count = (remaining_rows < file->visible_rows) ? remaining_rows : file->visible_rows;

    for (size_t i = 0; i < file->rows_count; ++i) {
        const size_t curr_row = file->upper_row + i;
        const line_t* curr_line = &file->text.lines[curr_row];
        const size_t remaining_cols = curr_line->used - file->leftmost_col;

        DrawTextEx(window->font,
                TextFormat("%zu", file->upper_row + i),
                (Vector2){ UI_BORDER_SIZE, UI_BORDER_SIZE + (UI_FONT_PADDING + UI_FONT_SIZE) * i },
                UI_FONT_SIZE, 0.0f, COLOR_TEXT);

        file->cols_count = (remaining_cols < file->visible_cols) ? remaining_cols : curr_line->used;
        for (size_t j = 0; j < file->cols_count; ++j) {
            const size_t curr_col = file->leftmost_col + j;
            if (curr_col > curr_line->used) continue; // avoid drawing out of view line gibberish

            const size_t curr_char = curr_line->data[curr_col];
            DrawTextEx(window->font,
                    TextFormat("%c", curr_char),
                    (Vector2){ UI_SIDEBAR_ABSOLUTE_SIZE + UI_BORDER_SIZE + (char_w * j), UI_BORDER_SIZE + (UI_FONT_SIZE + UI_FONT_PADDING) * i },
                    UI_FONT_SIZE, 0.0f, COLOR_TEXT);
        }
    }
}

void render_cursor(window_t* window, file_t* file)
{
    // Solves text misalign from special characters
    line_t* line = &file->text.lines[file->cursor_row];
    size_t col = 0;

    for (size_t i = 0; i < file->cursor_col; ++i) {
        col += ((unsigned char)line->data[i] & 0xC0) != 0x80;
    }

    // Draw cursor indicator
    float char_w = MeasureTextEx(window->font, "C", UI_FONT_SIZE, 0.0f).x;
    float char_h = UI_FONT_SIZE;

    size_t screen_row = file->cursor_row - file->upper_row;
    size_t screen_col = file->cursor_col - file->leftmost_col;
    float x = UI_SIDEBAR_ABSOLUTE_SIZE + UI_BORDER_SIZE + (char_w * screen_col);
    float y = UI_BORDER_SIZE + ((UI_FONT_SIZE + UI_FONT_PADDING) * screen_row);

    switch (file->mode) {
        case MODE_NAV:
            DrawRectangle(x, y, char_w, char_h, COLOR_TEXT_SELECTED);

            // Re-draw inverted character over cursor
            if (file->cursor_col < file->text.lines[file->cursor_row].used) {
                int size = 0;
                int cp = GetCodepointNext(line->data + file->cursor_col, &size);
                DrawTextCodepoint(window->font, cp, (Vector2){ x, y }, UI_FONT_SIZE, COLOR_TEXT_INVERTED);
            }
            break;
        case MODE_EDIT:
            DrawLineEx((Vector2) { .x = x , .y = y }, (Vector2) { .x = x , .y = y + char_h }, 2.0f, mode_color[file->mode]);
            break;
        default: break;
    }
}
