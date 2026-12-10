#include <stdint.h>
#include <raylib.h>
#include "main.h"
#include "window.h"
#include "fonts.h"
#include "file.h"
#include "color.h"
#include "log.h"
#include "render.h"
#include "input.h"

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

    // Initialize UI
    if (font_load_embed(jetbrains_mono_data, UI_FONT_SIZE)) {
        LOG_WRN("Running program with default font\n");
    }
    window_update_sidebar_size(&window, &file);

    while (!WindowShouldClose())
    {
        // Update window context
        window.width = GetScreenWidth();
        window.height = GetScreenHeight();
        file_update(&file);

        // Calculate max text fit for window rendering
        file.lower_row = (window.height - (UI_BORDER_SIZE * 2)) / (UI_FONT_SIZE + UI_FONT_PADDING);

        // Check user input
        input_navigate(&file);

        BeginDrawing();
        {
            ClearBackground(COLOR_BACKGROUND);

            render_sidebar(&window);

            // Render window/file content
            for (size_t i = 0; i < file.text.used; ++i) {
                if (i <= file.lower_row) {
                    render_linenumber(&window, i);
                    render_text(&window, &file, i);
                }
            }

            render_cursor(&window, &file);
        }
        EndDrawing();
    }

    UnloadFont(window.font);
    file_free(&file);

    CloseWindow();

    return 0;
}
