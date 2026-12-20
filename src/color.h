#ifndef COLOR_H_
#define COLOR_H_

#define HEX2CLR(hex) (Color) {    \
    .r = ((hex) >> 24) & 0xFF,    \
    .g = ((hex) >> 16 ) & 0xFF,   \
    .b = ((hex) >> 8) & 0xFF,     \
    .a = (hex) & 0xFF             \
}

#define HEX2CLRCONST(hex) {       \
    .r = ((hex) >> 24) & 0xFF,    \
    .g = ((hex) >> 16 ) & 0xFF,   \
    .b = ((hex) >> 8) & 0xFF,     \
    .a = (hex) & 0xFF             \
}

// Color table
#define COLOR_BAR            HEX2CLR(0xF1A300FF)
#define COLOR_BAR_BACKGROUND HEX2CLR(0x676767FF)
#define COLOR_SIDEBAR        HEX2CLR(0x3E3E3EFF)
#define COLOR_BACKGROUND     HEX2CLR(0x1E1E1EFF)
#define COLOR_TEXT           HEX2CLR(0xF1F1F1FF)
#define COLOR_TEXT_INVERTED  HEX2CLR(0x0E0E0EFF)
#define COLOR_TEXT_SELECTED  HEX2CLR(0xFFD700FF)

#endif // COLOR_H_
