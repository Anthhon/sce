#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"
#include "log.h"
#include "main.h"
#include "window.h"

static int text_grow(text_t* text)
{
    if (text == NULL) {
        LOG_ERR("Could not grow invalid text buffer\n");
        return 1;
    }

    size_t new_capacity = text->capacity * 2;
    line_t* tmp = (line_t*)realloc(text->lines, new_capacity * sizeof(*text->lines));
    if (tmp == NULL) {
        LOG_ERR("Could not grow text buffer\n");
        return 1;
    }

    text->lines = tmp;
    text->capacity = new_capacity;

    return 0;
}

static int text_init(text_t* text)
{
    if (text == NULL) return 1;

    text->used = 0;
    text->capacity = 1;
    text->lines = (line_t*)calloc(text->capacity, sizeof(*text->lines));
    if (text->lines == NULL) {
        LOG_ERR("Could not allocate enough memory\n");
        return 1;
    }

    return 0;
}

static int line_grow(line_t* line)
{
    if (line == NULL) {
        LOG_ERR("Could not grow invalid line buffer\n");
        return 1;
    }

    size_t new_capacity = line->capacity * 2;
    char* tmp = (char*)realloc(line->data, new_capacity * sizeof(*line->data));
    if (tmp == NULL) {
        LOG_ERR("Could not grow line buffer\n");
        return 1;
    }

    line->data = tmp;
    line->capacity = new_capacity;

    return 0;
}

static int line_append(char c, line_t* line)
{
    if (line == NULL) {
        LOG_ERR("Could not append character to NULL line\n");
        return 1;
    }

    if (line->used + 1 == line->capacity) {
        if (line_grow(line)) return 1;
    }

    line->data[line->used++] = c;
    line->data[line->used] = '\0';

    return 0;
}

static int line_init(line_t* line)
{
    if (line == NULL) return 1;

    line->used = 0;
    line->capacity = 2;
    line->data = (char*)calloc(line->capacity, sizeof(*line->data));
    if (line->data == NULL) {
        LOG_ERR("Could not allocate enough memory\n");
        return 1;
    }

    return 0;
}

int line_remove(text_t* text, size_t row_pos)
{
    if (text == NULL) {
        LOG_ERR("Trying to remove line from NULL text buffer\n");
        return 1;
    }

    if (row_pos >= text->used) {
        LOG_ERR("Trying to remove line out of bounds\n");
        return 1;
    }

    if (text->used == 1) return 0;

    free(text->lines[row_pos].data);
    memmove(&text->lines[row_pos], &text->lines[row_pos + 1], (text->used - row_pos - 1) * sizeof(*text->lines));
    --text->used;
    memset(&text->lines[text->used], 0, sizeof(*text->lines));

    return 0;
}

int line_split(text_t* text, size_t source_row, size_t source_col)
{
    if (text == NULL || source_row >= text->used) {
        LOG_ERR("Trying to join line out of bounds\n");
        return 1;
    }

    if (line_insert(text, source_row + 1)) return 1;

    line_t* source = &text->lines[source_row];
    line_t* target = &text->lines[source_row + 1];

    for (size_t i = source->used - 1; i >= source_col; --i) {
        if (char_insert(target, 0, source->data[i])) return 1;
        if (char_remove(source, source->data[i])) return 1;
        source->used -= 1;
    }

    return 0;
}

int line_join(text_t* text, size_t row_pos)
{
    if (text == NULL || row_pos == 0 || row_pos >= text->used) {
        LOG_ERR("Trying to join line out of bounds\n");
        return 1;
    }

    line_t* prev = &text->lines[row_pos - 1];
    const line_t* curr = &text->lines[row_pos];

    for (size_t i = 0; i < curr->used; ++i) {
        if (char_insert(prev, prev->used, curr->data[i])) return 1;
    }

    return line_remove(text, row_pos);
}

int line_insert(text_t* text, size_t row_pos)
{
    if (text == NULL) {
        LOG_ERR("Trying to insert line at NULL text buffer\n");
        return 1;
    }

    if (row_pos > text->used) {
        LOG_ERR("Trying to insert line out of bounds\n");
        return 1;
    }

    if (text->used == text->capacity) {
        if (text_grow(text)) return 1;
    }

    line_t new_line;
    if (line_init(&new_line)) return 1;

    memmove(&text->lines[row_pos + 1], &text->lines[row_pos], (text->used - row_pos) * sizeof(*text->lines));
    text->lines[row_pos] = new_line;
    ++text->used;

    return 0;
}

static int line_new(text_t* text)
{
    if (text == NULL) return 1;

    if (text->used == text->capacity) {
        if (text_grow(text)) return 1;
    }

    if (line_init(&text->lines[text->used])) return 1;
    ++text->used;

    return 0;
}

static int file_parse(file_t* file, const char* content)
{
    if (text_init(&file->text)) {
        LOG_ERR("Could not initialize %s text buffer\n", file->name);
        return 1;
    }

    if (line_new(&file->text)) {
        LOG_ERR("Could not initialize %s line buffer\n", file->name);
        return 1;
    }

    for (size_t i = 0; i < file->length; ++i) {
        char curr_char = content[i];

        if (curr_char == '\r') continue;

        if (curr_char == '\n') {
            if (line_new(&file->text)) return 1;
            continue;
        }

        if (curr_char == '\t') {
            for (int i = 0; i < 4; ++i) {
                if (line_append(' ', &file->text.lines[file->text.used - 1])) return 1;
            }
            continue;
        }

        if (line_append(curr_char, &file->text.lines[file->text.used - 1])) return 1;
    }

    return 0;
}

int file_load(file_t* file, char* name)
{
    if (file == NULL || name == NULL) return 1;
    if (file_check(name)) return 1;

    memset(file, 0, sizeof(*file));
    file->name = name;
    file->last_modified = GetFileModTime(name);

    char* content = LoadFileText(name);
    if (content == NULL) {
        LOG_ERR("Could not read %s\n", name);
        return 1;
    }
    file->length = strlen(content);

    int failed = file_parse(file, content);
    UnloadFileText(content);

    if (failed) {
        file_free(file);
        return 1;
    }

    return 0;
}

void file_free(file_t* file)
{
    if (file == NULL) return;

    if (file->text.lines != NULL) {
        for (size_t i = 0; i < file->text.used; ++i) {
            free(file->text.lines[i].data);
        }
        free(file->text.lines);
    }

    memset(&file->text, 0, sizeof(file->text));
    file->length = 0;
}

void file_update(file_t* file)
{
    long curr_file_modtime = GetFileModTime(file->name);

    if (curr_file_modtime != 0 && curr_file_modtime != file->last_modified) {
        file_t new_file = {0};

        if (file_load(&new_file, file->name) == 0) {
            size_t row = file->cursor_row;
            size_t col = file->cursor_col;

            file_free(file);
            *file = new_file;

            file->cursor_row = (row < file->text.used) ? row : file->text.used - 1;
            size_t len = file->text.lines[file->cursor_row].used;
            file->cursor_col = (col < len) ? col : len;

            window_update_sidebar_size(&window, file);
        } else {
            file->last_modified = curr_file_modtime;
        }
    }
}

int file_check(char* filepath)
{
    if (!FileExists(filepath)) {
        LOG_ERR("Couldn't find %s\n", filepath);
        return 1;
    }

    if (!IsPathFile(filepath)) {
        LOG_ERR("%s is not a file\n", filepath);
        return 1;
    }

    return 0;
}
int char_remove(line_t* line, size_t pos)
{
    if (line == NULL) {
        LOG_ERR("Could not remove character from NULL line\n");
        return 1;
    }
    if (pos >= line->used) return 0;

    memmove(&line->data[pos], &line->data[pos + 1], line->used - pos);
    --line->used;

    return 0;
}

int char_insert(line_t* line, size_t pos, char input)
{
    if (line == NULL) {
        LOG_ERR("Could not insert character into NULL line\n");
        return 1;
    }
    if (pos > line->used + 1) {
        LOG_ERR("Insert position out of bounds\n");
        return 1;
    }

    // makes room for used + input + '\0'
    if (line->used + 2 > line->capacity) {
        if (line_grow(line)) return 1;
    }

    memmove(line->data + pos + 1, line->data + pos, line->used - pos + 1);
    line->data[pos] = input;
    ++line->used;

    return 0;
}
