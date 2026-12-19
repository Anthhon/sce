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

    while (!window.is_closed)
    {
        // Update window context
        window.width = GetScreenWidth();
        window.height = GetScreenHeight();

        file_update(&file);

        // Calculate max text fit for window rendering
        file.visible_rows = (window.height - (UI_BORDER_SIZE * 2)) / (UI_FONT_SIZE + UI_FONT_PADDING);
        if (file.visible_rows == 0) file.visible_rows = 1;

        float char_w = MeasureTextEx(window.font, "C", UI_FONT_SIZE, 0.0f).x;
        file.visible_cols = (window.width - UI_BORDER_SIZE - ((UI_BORDER_SIZE * 2) + window.sidebar_len)) / (char_w);
        if (file.visible_cols == 0) file.visible_cols = 1;

        // Check user input
        input_check(&window, &file);

        // TODO: Add mode user UI feedback

        BeginDrawing();
        {
            ClearBackground(COLOR_BACKGROUND);

            render_file_content(&window, &file);
            render_cursor(&window, &file);
            render_position_bar(&window, &file);

            // Render content limit indicator
            size_t row_size = UI_FONT_SIZE + UI_FONT_PADDING;
            size_t line_y = 0;

            if ((file.upper_row + file.visible_rows) == file.text.used) {
                line_y = UI_BORDER_SIZE + (row_size * file.visible_rows) + UI_CONTENT_LIMIT_PADDING;
                DrawLineEx((Vector2){ .x = UI_BORDER_SIZE, .y = line_y }, (Vector2) { .x = UI_BORDER_SIZE + window.sidebar_len, .y = line_y },
                        1.0f, HEX2CLR(0xFFFFFFFF));
            }

        }
        EndDrawing();
    }

    UnloadFont(window.font);
    file_free(&file);

    CloseWindow();

    return 0;
}
