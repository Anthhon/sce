#include <stdbool.h>
#include <raylib.h>
#include "file.h"
#include "log.h"

int file_load(file_t* file, char* name)
{
    if (file_check(name)) return 1;

    file->name = name;
    file->last_modified = GetFileModTime(file->name);
    file->content = LoadFileText(file->name);

    return (file->content == NULL) ? 1 : 0;    
}

int file_check(char* filepath)
{
    if (!FileExists(filepath)) {
        LOG_ERR("Couldn't find %s\n", filepath);
        return 1;
    };

    if (!IsPathFile(filepath)) {
        LOG_ERR("%s is not a file\n", filepath);
        return 1;
    };

    return 0;
}
