#include <raylib.h>
#include "input.h"
#include "file.h"
#include "log.h"
#include "modes.h"
#include "window.h"

// Check for punctuated chars
static inline bool is_cont(char c) { return ((unsigned char)c & 0xC0) == 0x80; }

// Update line position when coming from a greater/smaller line
static inline void update_cursor_col(file_t* file)
{
    line_t* curr_line = &file->text.lines[file->cursor_row];
    size_t cursor_col_max = (curr_line->used) ? curr_line->used - 1 : 0; 
    if (file->cursor_col > cursor_col_max) file->cursor_col = cursor_col_max;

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

static bool key_repeat_braked(int key, int brake, float* timer)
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

static bool key_repeat(int key, float* timer)
{
    if (IsKeyPressed(key)) {
        *timer = REPEAT_DELAY;
        return true;
    }
    if (!IsKeyDown(key)) return false;

    *timer -= GetFrameTime();
    if (*timer <= 0.0f) {
        *timer = REPEAT_STEP;
        return true;
    }

    return false;
}

static float left_timer, down_timer, up_timer, right_timer;
static float delete_timer;
void input_check(window_t* window, file_t* file)
{
    line_t* curr_line = &file->text.lines[file->cursor_row];
    const size_t cursor_col_max = (curr_line->used) ? curr_line->used - 1 : 0;
    const mode_t curr_mode = file->mode;

    // TODO: Think about a better not so much biblically accurate solution
    //
    // Obs.: This entire shit looks obscure as fuck but the entirety of it is just, when navigating allow 
    // the entire set of keys as 'hjlk', arrows and scroll and when editing remove the 'hjlk'

    if (((curr_mode != EDIT) && (key_repeat_braked(KEY_H, KEY_L, &left_timer) || key_repeat_braked(KEY_BACKSPACE, KEY_L, &right_timer))) || 
            (key_repeat_braked(KEY_LEFT, KEY_RIGHT, &left_timer))) {
        if (file->cursor_col) {
            do { --file->cursor_col; } while (file->cursor_col && is_cont(curr_line->data[file->cursor_col]));
        } else if (file->cursor_row > 0) {
            --file->cursor_row;

            line_t prev_row = file->text.lines[file->cursor_row];
            file->cursor_col = prev_row.used - 1;
        }
    } else if (((curr_mode != EDIT) && (key_repeat_braked(KEY_L, KEY_H, &right_timer) || key_repeat_braked(KEY_SPACE, KEY_H, &right_timer))) ||
            (key_repeat_braked(KEY_RIGHT, KEY_LEFT, &right_timer))) {
        if (file->cursor_col < cursor_col_max) {
            do { ++file->cursor_col; } while (file->cursor_col < cursor_col_max && is_cont(curr_line->data[file->cursor_col]));
        } else if (file->cursor_row < file->text.used - 1) {
            ++file->cursor_row;
            file->cursor_col = 0;
        }
    }
    if (((curr_mode != EDIT) && (key_repeat_braked(KEY_J, KEY_K, &down_timer) || GetMouseWheelMove() < 0.0f)) ||
            ((key_repeat_braked(KEY_DOWN, KEY_UP, &down_timer) || GetMouseWheelMove() < 0.0f))) {
        if (file->cursor_row < file->text.used - 1) {
            ++file->cursor_row;
            update_cursor_col(file);
        } else {
            file->cursor_col = cursor_col_max;
        }
    } else if (((curr_mode != EDIT) && (key_repeat_braked(KEY_K, KEY_J, &up_timer) || GetMouseWheelMove() > 0.0f)) ||
            ((key_repeat_braked(KEY_UP, KEY_DOWN, &up_timer) || GetMouseWheelMove() > 0.0f))) {
        if (file->cursor_row > 0) {
            --file->cursor_row;
            update_cursor_col(file);
        } else {
            file->cursor_col = 0;
        }
    }

    int key_input = GetKeyPressed();
    switch (file->mode) {
        case NAVIGATE:
            if (IsKeyPressed(KEY_ESCAPE)) {
                window->is_closed = true;
            }

            if (key_input == KEY_I) {
                file->mode = EDIT;
            } else if (key_input == KEY_A) {
                file->mode = EDIT;
                if (file->cursor_col) ++file->cursor_col;
            }

            if (key_input == KEY_G) {
                if (IsKeyDown(KEY_LEFT_SHIFT)) {
                    file->cursor_row = file->text.used - 1;
                } else {
                    file->cursor_row = 0;
                }
            }

            if (key_input == KEY_O) {
                size_t curr_row = file->cursor_row;
                if (IsKeyDown(KEY_LEFT_SHIFT) ) {
                    if (curr_row == 0) {
                        text_line_insert(&file->text, 0);
                    } else {
                        text_line_insert(&file->text, curr_row);
                    }
                    file->cursor_col = 0;
                    file->mode = EDIT;
                } else {
                    text_line_insert(&file->text, curr_row + 1);
                    file->cursor_row += 1;
                    file->cursor_col = 0;
                    file->mode = EDIT;
                }
            }

            if (key_input == KEY_FOUR && IsKeyDown(KEY_LEFT_SHIFT)) {
                file->cursor_col = cursor_col_max; 
            } else if (key_input == KEY_ZERO) {
                file->cursor_col = 0;
            }

            update_visible_content(file);
            break;
        case EDIT:
            if (IsKeyPressed(KEY_ESCAPE)) {
                file->mode = NAVIGATE;
                if (file->cursor_col) --file->cursor_col;
            }

            if (key_repeat(KEY_BACKSPACE, &delete_timer)) {
                if (cursor_col_max == 0 && file->cursor_col == 0) {
                    text_line_remove(&file->text, file->cursor_row);
                    if (file->cursor_row > 0) {
                        --file->cursor_row;
                        file->cursor_col = file->text.lines[file->cursor_row].used;
                    }
                } else {
                    char_remove(curr_line, file->cursor_col - 1);
                    --file->cursor_col;
                }
            } else if (key_repeat(KEY_DELETE, &delete_timer)) {
                char_remove(curr_line, file->cursor_col);
            }

            char input_char = GetCharPressed();
            if (input_char != 0 && GetKeyName(key_input) != NULL) {
                char_insert(curr_line, file->cursor_col, input_char);
                ++file->cursor_col;
            }

            break;
        default: LOG_CRT(1, "Congrats, you executed an undefined mode somehow\n");
    }
}
