#ifndef FILE_H_
#define FILE_H_

typedef struct {
    char* name;
    char* content;
    int last_modified;
} file_t;


int file_load(file_t* file, char* name);
int file_check(char* filepath);

#endif // FILE_H_
