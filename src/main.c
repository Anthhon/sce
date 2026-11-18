#include <stdint.h>
#include <raylib.h>
#include "window.h"
#include "fonts.h"
#include "file.h"
#include "color.h"
#include "log.h"

#define UI_FONT_SIZE 24
#define UI_BAR_SIZE 32.f
#define UI_SIDEBAR_SIZE 32.f
#define UI_BORDER_SIZE 16.f
#define UI_FONT_PADDING (float)UI_FONT_SIZE / 10.f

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
    if (font_load_embed(jetbrains_mono_data, UI_FONT_SIZE)) {
        LOG_WRN("Running program with default font\n");
    }

    while (!WindowShouldClose())
    {
        window.width = GetScreenWidth();
        window.height = GetScreenHeight();

        int curr_file_modtime = GetFileModTime(file.name);
        if (curr_file_modtime > file.last_modified) {
            file_t new_file = {0};
            if (file_load(&new_file, file.name) == 0) {
                file_free(&file);
                file = new_file;
            } else {
                file.last_modified = curr_file_modtime;
            }
        }

        BeginDrawing();
        {
            ClearBackground(COLOR_BACKGROUND);

            // Render UI boilerplate
            DrawRectangle(0, 0, UI_SIDEBAR_SIZE, window.height, COLOR_SIDEBAR);

            // Render file content
            for (size_t i = 0; i < file.text.used; ++i) {
                // Render UI sidebar line count
                DrawTextEx(
                        window.font,
                        TextFormat("%u", i),
                        (Vector2){ 0, UI_BORDER_SIZE + (UI_FONT_PADDING + window.font.baseSize) * i },
                        UI_FONT_SIZE,
                        0.0f,
                        COLOR_TEXT
                        );

                DrawTextEx(
                        window.font,
                        file.text.lines[i].data,
                        (Vector2){ UI_SIDEBAR_SIZE + UI_BORDER_SIZE, UI_BORDER_SIZE + (UI_FONT_PADDING + window.font.baseSize) * i },
                        UI_FONT_SIZE,
                        0.0f,
                        COLOR_TEXT
                        );
            }
        }
        EndDrawing();
    }

    UnloadFont(window.font);
    file_free(&file);

    CloseWindow();

    return 0;
}
