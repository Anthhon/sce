#ifndef FONTS_H_
#define FONTS_H_

#include <raylib.h>

extern const unsigned char jetbrains_mono_data[];

Font LoadFontEmbed(const unsigned char* font_data, int fontSize);

#endif // FONTS_H_

