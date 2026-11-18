#ifndef FILE_H_
#define FILE_H_

#include <stdlib.h>

typedef struct {
    char* data; // Null terminated

    size_t used;
    size_t capacity;
} line_t;

typedef struct {
    line_t* lines;

    size_t used; // Number of lines
    size_t capacity;
} text_t;

typedef struct {
    char* name;
    long last_modified;
    size_t length; // Bytes of loaded content

    text_t text;
} file_t;

int file_load(file_t* file, char* name);
int file_check(char* filepath);
void file_free(file_t* file);

#endif // FILE_H_
