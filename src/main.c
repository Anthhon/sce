#include <stdint.h>
#include <raylib.h>
#include "window.h"
#include "fonts.h"
#include "file.h"
#include "color.h"
#include "log.h"

#define REQUIRED_ARGS \
    REQUIRED_STRING_ARG(input_file, "input", "Input file path")

#define BOOLEAN_ARGS \
    BOOLEAN_ARG(help, "-h", "Show help")

#include "easyargs.h"

int main(int argc, char** argv)
{
    // Parsing arguments
    char* program = argv[0];
    args_t args = make_default_args();
    if (!parse_args(argc, argv, &args) || args.help) {
        print_help(program);
        return 1;
    }

    file_t file = {0};
    if (file_load(&file, args.input_file)) {
        LOG_CRT(1, "Failed to load: %s\n", args.input_file);
    }

    // Initializing window context
    SetConfigFlags(window.flags);
    InitWindow(window.width, window.height, window.name);
    SetTargetFPS(window.fps);

    // Load custom embed font
    if (font_load_embed(jetbrains_mono_data, FONT_SIZE)) {
        LOG_WRN("Running program with default font\n");
    }

    while (!WindowShouldClose())
    {
        // Reload file when modified
        int curr_file_modtime = GetFileModTime(file.name);
        if (curr_file_modtime > file.last_modified) {
            char* new_content = LoadFileText(file.name);

            if (new_content != NULL) {
                UnloadFileText(file.content);
                file.content = new_content;
                file.last_modified = curr_file_modtime;
            }
        }

        BeginDrawing();
        {
            ClearBackground(COLOR_BACKGROUND);
            DrawTextEx(
                    window.font,
                    file.content,
                    (Vector2){ 32.0f, 32.0f },
                    window.font.baseSize,
                    0.0f,
                    COLOR_TEXT
                    );
        }
        EndDrawing();
    }

    UnloadFont(window.font);
    UnloadFileText(file.content);

    CloseWindow();

    return 0;
}
