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

        // Check user input
        input_navigate(&file);

        BeginDrawing();
        {
            ClearBackground(COLOR_BACKGROUND);

            render_sidebar(&window);

            // Render window/file content
            for (size_t i = 0; i < file.text.used; ++i) {
                render_linenumber(&window, i);
                render_text(&window, &file, i);
            }

            render_cursor(&window, &file);

            // TODO: Round corners should be behind compilation flags
            // TODO: Boilerplate footbar ///
            const char* mode_text = "Editing";
            int mode_size = MeasureTextEx(window.font, mode_text, window.font.baseSize, .0f).x;
            Rectangle mode_base = (Rectangle){
                .width =  (window.font.recs->width * 2) + mode_size,
                .height = (UI_FONT_PADDING * 2) + window.font.recs->height,
                .x = (UI_BORDER_SIZE * 2) + window.sidebar_len + UI_BORDER_SIZE,
                .y = window.height - window.font.recs->height - UI_BORDER_SIZE - (UI_FONT_PADDING * 2),
            };

            DrawRectangleRounded(mode_base, 0.f, 10, COLOR_TEXT_SELECTED);
            DrawTextEx(window.font,
                    mode_text,
                    (Vector2){ (UI_BORDER_SIZE * 2) + window.sidebar_len + UI_BORDER_SIZE + window.font.recs->width, window.height - window.font.recs->height - UI_BORDER_SIZE - UI_FONT_PADDING },
                    window.font.baseSize, 0.0f, COLOR_TEXT_INVERTED);

            const char* lines_text = TextFormat("%zu lines", file.text.used - 1);
            int lines_size = MeasureTextEx(window.font, lines_text, window.font.baseSize, .0f).x;
            Rectangle lines_base = (Rectangle){
                .width =  (window.font.recs->width * 2) + lines_size,
                .height = (UI_FONT_PADDING * 2) + window.font.recs->height,
                .x = mode_base.x + mode_base.width,
                .y = window.height - window.font.recs->height - UI_BORDER_SIZE - (UI_FONT_PADDING * 2),
            };

            DrawRectangleRounded(lines_base, 0.f, 10, COLOR_SIDEBAR);
            DrawTextEx(window.font,
                    lines_text,
                    (Vector2){ lines_base.x + window.font.recs->width, window.height - window.font.recs->height - UI_BORDER_SIZE - UI_FONT_PADDING },
                    window.font.baseSize, 0.0f, COLOR_TEXT);
            ///////////////////////////////
        }
        EndDrawing();
    }

    UnloadFont(window.font);
    file_free(&file);

    CloseWindow();

    return 0;
}
