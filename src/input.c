#include <raylib.h>
#include "file.h"

// Update line position when coming from a greater/smaller line
static inline void line_update_pos_max(file_t* file)
{
    size_t curr_line_max_pos = file->text.lines[file->file_pos].used; 
    if (file->line_pos > curr_line_max_pos) file->line_pos = curr_line_max_pos;
}

void input_navigate(file_t* file)
{
        if (IsKeyPressed(KEY_H)) {
            if (file->line_pos) {
                --file->line_pos;
            }
        }
        if (IsKeyPressed(KEY_L)) {
            size_t line_pos_max = file->text.lines[file->file_pos].used;
            if (file->line_pos < line_pos_max) {
                ++file->line_pos;
            }
        }
        if (IsKeyPressed(KEY_J)) {
            if (file->file_pos < file->text.used - 1) {
                ++file->file_pos;
                line_update_pos_max(file);
            }
        }
        if (IsKeyPressed(KEY_K)) {
            if (file->file_pos) {
                --file->file_pos;
                line_update_pos_max(file);
            }
        }
}
