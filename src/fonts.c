#include "fonts.h"
#include <stddef.h>
#include <raylib.h>

// Font filepaths to embed at final binary
const unsigned char jetbrains_mono_data[] = {
    #embed "../fonts/jetbrains/fonts/ttf/JetBrainsMono-Regular.ttf"
};

Font LoadFontEmbed(const unsigned char* font_data, int fontSize)
{
    Font font = { 0 };

    if (font_data != NULL)
    {
        // Loading font from memory data
        font = LoadFontFromMemory(".ttf", font_data, sizeof font_data, fontSize, NULL, 0);
    }

    return font;
}
