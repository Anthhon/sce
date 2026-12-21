#ifndef FILE_H_
#define FILE_H_

#include <stdlib.h>
#include "modes.h"

typedef struct {
    char* data;

    size_t used;
    size_t capacity;
} line_t;

typedef struct {
    line_t* lines;

    size_t used;
    size_t capacity;
} text_t;

typedef struct {
    char* name;
    long last_modified;
    size_t length;

    editor_mode_t mode;

    text_t text;
    size_t visible_rows;
    size_t visible_cols;
    size_t rows_count;
    size_t cols_count;
    size_t upper_row;
    size_t leftmost_col;

    size_t cursor_col;
    size_t cursor_row;
} file_t;

int char_insert(line_t* line, size_t pos, char c);
int char_remove(line_t* line, size_t pos);
int line_insert(text_t* text, size_t row_pos);
int line_remove(text_t* text, size_t row_pos);
int line_split(text_t* text, size_t source_row, size_t source_col);
int line_join(text_t* text, size_t row_pos);
int file_load(file_t* file, char* name);
int file_check(char* filepath);
void file_free(file_t* file);
void file_update(file_t* file);

#endif // FILE_H_
