#include <raylib.h>
#include "file.h"

// Check for punctuated chars
static inline bool is_cont(char c) { return ((unsigned char)c & 0xC0) == 0x80; }

// Update line position when coming from a greater/smaller line
static inline void line_update_pos_max(file_t* file)
{
    size_t curr_line_max_pos = file->text.lines[file->cursor_row].used; 
    if (file->cursor_col > curr_line_max_pos) file->cursor_col = curr_line_max_pos;

    const char* s = file->text.lines[file->cursor_row].data;
    while (file->cursor_col && is_cont(s[file->cursor_col])) --file->cursor_col;
}

void input_navigate(file_t* file)
{
    // Vertical move
    if (IsKeyPressed(KEY_H) && !IsKeyPressed(KEY_L)) {
        const char* s = file->text.lines[file->cursor_row].data;

        if (file->cursor_col) {
            do { --file->cursor_col; } while (file->cursor_col && is_cont(s[file->cursor_col]));
        }
    }
    if (IsKeyPressed(KEY_L) && !IsKeyPressed(KEY_H)) {
        const char* s = file->text.lines[file->cursor_row].data;
        size_t cursor_col_max = file->text.lines[file->cursor_row].used;

        if (file->cursor_col < cursor_col_max) {
            do { ++file->cursor_col; } while (file->cursor_col < cursor_col_max && is_cont(s[file->cursor_col]));
        }
    }

    // Horizontal move
    if (IsKeyPressed(KEY_J) && !IsKeyPressed(KEY_K)) {
        if (file->cursor_row < file->text.used - 1) {
            ++file->cursor_row;
            line_update_pos_max(file);
        }
    }
    if (IsKeyPressed(KEY_K) && !IsKeyPressed(KEY_J)) {
        if (file->cursor_row) {
            --file->cursor_row;
            line_update_pos_max(file);
        }
    }
}
