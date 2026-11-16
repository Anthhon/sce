#include <stdint.h>
#include <raylib.h>
#include "window.h"
#include "fonts.h"
#include "file.h"
#include "color.h"
#include "log.h"

#define FONT_SIZE 32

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

    // Getting file content
    if (!FileExists(args.input_file)) {
        LOG_ERR(1, "%s does not exist!\n", args.input_file);
    } else if (!IsPathFile(args.input_file)) {
        LOG_ERR(1, "%s is not a file path\n", args.input_file);
    }

    file_t file = {0};
    file.name = args.input_file;
    file.last_modified = GetFileModTime(file.name);
    file.content = LoadFileText(file.name);
    if (file.content == NULL) {
        LOG_ERR(1, "Failed to load %s\n", file.name);

    }

    // Initializing window context
    SetConfigFlags(window.flags);
    InitWindow(window.width, window.height, window.name);
    SetTargetFPS(window.fps);

    // Load custom font
    Font font = LoadFontEmbed(jetbrains_mono_data, FONT_SIZE);
    if (font.texture.id == 0) {
        LOG_WRN("Failed to load font\n");
    }

    GenTextureMipmaps(&font.texture);
    SetTextureFilter(font.texture, TEXTURE_FILTER_ANISOTROPIC_16X);
    SetTextLineSpacing(2);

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
                    font,
                    file.content,
                    (Vector2){ 0.0f, 0.0f },
                    font.baseSize,
                    0.0f,
                    COLOR_TEXT
                    );
        }
        EndDrawing();
    }

    UnloadFont(font);
    UnloadFileText(file.content);

    CloseWindow();

    return 0;
}
