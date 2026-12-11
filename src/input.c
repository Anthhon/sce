#include <raylib.h>
#include "input.h"
#include "file.h"
#include "log.h"

// Check for punctuated chars
static inline bool is_cont(char c) { return ((unsigned char)c & 0xC0) == 0x80; }

// Update line position when coming from a greater/smaller line
static inline void update_cursor_col(file_t* file)
{
    size_t curr_line_max_pos = file->text.lines[file->cursor_row].used; 
    if (file->cursor_col > curr_line_max_pos) file->cursor_col = curr_line_max_pos;

    const char* s = file->text.lines[file->cursor_row].data;
    while (file->cursor_col && is_cont(s[file->cursor_col])) --file->cursor_col;
}

static inline void update_visible_content(file_t* file)
{
    // Vertical limits
    if (file->cursor_row < file->upper_row) {
        file->upper_row = file->cursor_row;
    } else if (file->cursor_row >= file->upper_row + file->visible_rows) {
        file->upper_row = file->cursor_row - file->visible_rows + 1;
    }

    // Horizontal bounds
    if (file->cursor_col < file->leftmost_col) {
        file->leftmost_col = file->cursor_col;
    } else if (file->cursor_col >= file->leftmost_col + file->visible_cols - 1) {
        file->leftmost_col = file->cursor_col - file->visible_cols + 1;
    }
}

static bool key_repeat(int key, int brake, float* timer)
{
    if (IsKeyPressed(key) && !IsKeyPressed(brake)) {
        *timer = REPEAT_DELAY;
        return true;
    }
    if (!IsKeyDown(key) || IsKeyDown(brake)) return false;

    *timer -= GetFrameTime();
    if (*timer <= 0.0f) {
        *timer = REPEAT_STEP;
        return true;
    }

    return false;
}

static float h_timer, j_timer, k_timer, l_timer;
void input_navigate(file_t* file)
{
    // Horizontal move
    if (key_repeat(KEY_H, KEY_L, &h_timer)) {
        const char* s = file->text.lines[file->cursor_row].data;

        if (file->cursor_col) {
            do { --file->cursor_col; } while (file->cursor_col && is_cont(s[file->cursor_col]));
        }
    } else if (key_repeat(KEY_L, KEY_H, &l_timer)) {
        const char* s = file->text.lines[file->cursor_row].data;
        size_t cursor_col_max = file->text.lines[file->cursor_row].used;

        if (file->cursor_col < cursor_col_max) {
            do { ++file->cursor_col; } while (file->cursor_col < cursor_col_max && is_cont(s[file->cursor_col]));
        }
    }

    // Vertical move
    if (key_repeat(KEY_J, KEY_K, &j_timer) || GetMouseWheelMove() < 0.0f) {
        if (file->cursor_row < file->text.used - 1) {
            ++file->cursor_row;
            update_cursor_col(file);
        }
    } else if (key_repeat(KEY_K, KEY_J, &k_timer) || GetMouseWheelMove() > 0.0f) {
        if (file->cursor_row) {
            --file->cursor_row;
            update_cursor_col(file);
        }
    }

    update_visible_content(file);
}
