#ifndef FONTS_H_
#define FONTS_H_

#include <raylib.h>

#define CODEPOINTS_BASE (0x20)
#define CODEPOINTS_LEN (0x100 - CODEPOINTS_BASE)

extern const unsigned char jetbrains_mono_data[];

int font_load_embed(const unsigned char* font_data, int font_size);

#endif // FONTS_H_

