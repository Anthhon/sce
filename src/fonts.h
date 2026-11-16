#ifndef FONTS_H_
#define FONTS_H_

#define FONT_SIZE 32

#include <raylib.h>

extern const unsigned char jetbrains_mono_data[];

int font_load_embed(const unsigned char* font_data, int font_size);

#endif // FONTS_H_

