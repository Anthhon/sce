#include <raylib.h>
#include "input.h"
#include "action.h"
#include "file.h"
#include "log.h"
#include "modes.h"
#include "window.h"

// Check for punctuated chars
static inline bool is_cont(char c) { return ((unsigned char)c & 0xC0) == 0x80; }

// Byte offset of the char after the one at 'pos'
static inline size_t next_char(const line_t* line, size_t pos)
{
    if (pos >= line->used) return line->used;
    do { ++pos; } while (pos < line->used && is_cont(line->data[pos]));
    return pos;
}

// Byte offset of the char before the one at 'pos'
static inline size_t prev_char(const line_t* line, size_t pos)
{
    if (pos == 0) return 0;
    do { --pos; } while (pos > 0 && is_cont(line->data[pos]));
    return pos;
}

// Remove the whole (possibly multibyte) char starting at 'pos'
static inline void char_remove_at(line_t* line, size_t pos)
{
    for (size_t n = next_char(line, pos) - pos; n > 0; --n) char_remove(line, pos);
}

// Update the content limits to what should appear in the user screen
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

// Update line position when coming from a greater line
static inline void update_cursor_col(file_t* file)
{
    const line_t* curr_line = &file->text.lines[file->cursor_row];
    const size_t cursor_col_max = (curr_line->used) ? curr_line->used - 1 : 0; 
    if (file->cursor_col > cursor_col_max) file->cursor_col = cursor_col_max;

    const char* s = file->text.lines[file->cursor_row].data;
    while (file->cursor_col && is_cont(s[file->cursor_col])) --file->cursor_col;
}

// If a pair of opposite actions are activated, at the same time, negate both
static inline void action_cancel_pair(const action_t a, const action_t b)
{
    actions[a].is_negated = actions[b].is_negated = (actions[a].is_down && actions[b].is_down);
}

// Check whether to return if an specific action is activated
static bool is_shift_pressed;
static inline bool action_check(const action_t action)
{
    const action_state_t state = actions[action];
    return (state.is_pressed || state.is_holding) && !state.is_negated;
}

// Ps.: This system should check check correctly when a key is being pressed, down or being hold,
// also it should check if the action key is being negated by the brake key
static void key_buffer_check(editor_mode_t mode)
{
    float dt = GetFrameTime();

    for (size_t i = 0; i < ACT_COUNT; ++i) {
        action_state_t* curr_action = &actions[i];
        bool is_pressed = false;
        bool is_down = false;
        bool need_shift = bindings[mode][i].shifted;
        bool shift_pressed = IsKeyDown(KEY_LEFT_SHIFT);

        for (int j = 0; j < MAX_BINDS && bindings[mode][i].keys[j]; ++j) {
            int curr_key = bindings[mode][i].keys[j];
            is_pressed |= IsKeyPressed(curr_key);
            is_down |= IsKeyDown(curr_key);

        }

        if (need_shift) {
            is_pressed &= shift_pressed;
            is_down &= shift_pressed;
        }

        curr_action->is_pressed = is_pressed;
        curr_action->is_down = is_down;

        // Tracks if user is holding a key for at least 'REPEAT_DELAY'
        // time, already correct for 'dt' metrics.
        curr_action->is_holding = false;
        if (curr_action->is_pressed) {
            curr_action->hold_timer = REPEAT_DELAY;
        } else if (!curr_action->is_down) {
            curr_action->hold_timer = 0.0f;
        } else if (curr_action->hold_timer > 0.0f) {
            curr_action->hold_timer -= dt;
            if (curr_action->hold_timer <= 0.0f) {
                curr_action->hold_timer = REPEAT_STEP;
                curr_action->is_holding = true;
            }
        }
    }

    // Cancel all pairs of inverted navigation actions.
    // E.g.: user cannot go left and right at the same time
    action_cancel_pair(ACT_LEFT, ACT_RIGHT);
    action_cancel_pair(ACT_UP, ACT_DOWN);
}

void input_check(window_t* window, file_t* file)
{
    line_t* curr_line = &file->text.lines[file->cursor_row];
    const size_t cursor_col_max = (curr_line->used) ? curr_line->used : 0;
    const editor_mode_t curr_mode = file->mode;
    const size_t curr_row = file->cursor_row;

    // Check which actions where pressed at the current frame
    is_shift_pressed = IsKeyDown(KEY_LEFT_SHIFT);
    key_buffer_check(curr_mode);

    // Check for navigation related inputs
    if (action_check(ACT_LEFT)) {
        if (file->cursor_col) {
            do { --file->cursor_col; } while (file->cursor_col && is_cont(curr_line->data[file->cursor_col]));
        } else if (file->cursor_row > 0) {
            --file->cursor_row;

            line_t prev_row = file->text.lines[file->cursor_row];
            file->cursor_col = (prev_row.used) ? prev_row.used : 0;
        }
    } else if (action_check(ACT_RIGHT)) {
        if (file->cursor_col < cursor_col_max) {
            do { ++file->cursor_col; } while (file->cursor_col < cursor_col_max && is_cont(curr_line->data[file->cursor_col]));
        } else if (file->cursor_row < file->text.used - 1) {
            ++file->cursor_row;
            file->cursor_col = 0;
        }
    }

    if (action_check(ACT_DOWN) || GetMouseWheelMove() < 0.0f) {
        if (file->cursor_row < file->text.used - 1) {
            ++file->cursor_row;
            update_cursor_col(file);
        } else {
            file->cursor_col = cursor_col_max;
        }
    } else if (action_check(ACT_UP) || GetMouseWheelMove() > 0.0f) {
        if (file->cursor_row > 0) {
            --file->cursor_row;
            update_cursor_col(file);
        } else {
            file->cursor_col = 0;
        }
    }

    // Check specific actions
    if (action_check(ACT_INSERT)) {
        file->mode = MODE_EDIT;
    } else if (action_check(ACT_APPEND)) {
        file->cursor_col = next_char(&file->text.lines[file->cursor_row], file->cursor_col);
        file->mode = MODE_EDIT;
    }

    if (action_check(ACT_FILE_END)) {
        file->cursor_row = file->text.used - 1;
        update_cursor_col(file);
    } else if (action_check(ACT_FILE_START)) {
        file->cursor_row = 0;
        update_cursor_col(file);
    }

    if (action_check(ACT_NEW_LINE_ABOVE)) {
        if (curr_row == 0) {
            line_insert(&file->text, 0);
        } else {
            line_insert(&file->text, curr_row);
        }
        file->cursor_col = 0;
        file->mode = MODE_EDIT;
    } else if (action_check(ACT_NEW_LINE_BELOW)) {
        line_insert(&file->text, curr_row + 1);
        file->cursor_row += 1;
        file->cursor_col = 0;
        file->mode = MODE_EDIT;
    }

    if (action_check(ACT_LINE_END)) {
        file->cursor_col = cursor_col_max; 
    } else if (action_check(ACT_LINE_START)) {
        file->cursor_col = 0;
    }

    if (action_check(ACT_BACKSPACE)) {
        line_t* line = &file->text.lines[file->cursor_row];

        if (file->cursor_col > 0) {
            file->cursor_col = prev_char(line, file->cursor_col);
            char_remove_at(line, file->cursor_col);
        } else if (file->cursor_row > 0) {
            const size_t join_col = file->text.lines[file->cursor_row - 1].used;
            if (line_join(&file->text, file->cursor_row) == 0) {
                --file->cursor_row;
                file->cursor_col = join_col;
            }
        } else if (line->used == 0) {
            line_remove(&file->text, 0);
        }
    } else if (action_check(ACT_DELETE)) {
        char_remove(curr_line, file->cursor_col);
    }
    // Lines may have moved
    curr_line = &file->text.lines[file->cursor_row];

    switch (curr_mode) {
        case MODE_NAV:
            if (action_check(ACT_EXIT)) {
                window->is_closed = true;
            }

            break;
        case MODE_EDIT:
            if (action_check(ACT_ESCAPE_MODE)) {
                file->mode = MODE_NAV;
                file->cursor_col = prev_char(curr_line, file->cursor_col);
            }

            if (action_check(ACT_ENTER)) {
                if (file->cursor_row < file->text.used) {
                    line_split(&file->text, file->cursor_row, file->cursor_col);
                }
                file->cursor_col = 0;
                ++file->cursor_row;
                file->mode = MODE_EDIT;
            }

            if (action_check(ACT_SPACE)) {
                char_insert(curr_line, file->cursor_col, ' ');
                ++file->cursor_col;
            }

            // TODO: Accept with UTF-8 characters
            int key_input = GetKeyPressed();
            char input_char = GetCharPressed();
            if (input_char != 0 && GetKeyName(key_input) != NULL) {
                char_insert(curr_line, file->cursor_col, input_char);
                ++file->cursor_col;
            }

            break;
        default: break;
    }

    update_visible_content(file);
}
