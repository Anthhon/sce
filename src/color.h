#ifndef COLOR_H_
#define COLOR_H_

#define HEX2CLR(hex) (Color) { \
    .r = ((hex) >> 24) & 0xFF,    \
    .g = ((hex) >> 16 ) & 0xFF,   \
    .b = ((hex) >> 8) & 0xFF,     \
    .a = (hex) & 0xFF             \
}

// Color table
#define COLOR_BACKGROUND HEX2CLR(0x1E1E1EF1)
#define COLOR_TEXT HEX2CLR(0xF1F1F1FF)

#endif // COLOR_H_
