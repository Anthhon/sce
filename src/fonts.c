#include "window.h"
#include "fonts.h"
#include "log.h"
#include <stddef.h>
#include <raylib.h>

// Font filepaths to embed at final binary
const unsigned char jetbrains_mono_data[] = {
    #embed "../fonts/jetbrains/fonts/ttf/JetBrainsMono-Regular.ttf"
};

// WARNING: current parameters are implemented in a way that this
// functions can later be used to import a variety of fonts
int font_load_embed(const unsigned char* font_data, int font_size)
{
    if (font_data != NULL) {
        int codepoints[CODEPOINTS_LEN];
        for (int i = 0; i < CODEPOINTS_LEN; ++i) codepoints[i] = CODEPOINTS_BASE + i;
        window.font = LoadFontFromMemory(".ttf", font_data, sizeof jetbrains_mono_data,
                font_size, codepoints, CODEPOINTS_LEN);
    }

    if (window.font.texture.id == 0) {
        LOG_ERR("Could not load font texture\n");
        window.font = GetFontDefault();
        return 1;
    }

    GenTextureMipmaps(&window.font.texture);
    SetTextureFilter(window.font.texture, TEXTURE_FILTER_ANISOTROPIC_16X);
    SetTextLineSpacing(2);

    return 0;
}

