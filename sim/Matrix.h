#ifndef SIM_MATRIX_H
#define SIM_MATRIX_H

#include "ArduinoShim.h"
#include "GlcdFont.h"

#ifndef _swap_int16_t
#define _swap_int16_t(a, b)                                                    \
  {                                                                            \
    int16_t t = a;                                                             \
    a = b;                                                                     \
    b = t;                                                                     \
  }
#endif

// Host replacement of the LED panel driver : draws into a RGB565 frame buffer.
// Text is drawn like Adafruit GFX does with its classic font, transparent background.
class RGBmatrixPanel {
public:
    static const int width = 64;
    static const int height = 16;

    void setCursor(int16_t x, int16_t y) {
        cursorX = x;
        cursorY = y;
    }

    void fillScreen(uint16_t color) {
        for (int x = 0; x < width; x++) {
            for (int y = 0; y < height; y++) {
                buffer[x][y] = color;
            }
        }
    }

    void writePixel(int16_t x, int16_t y, uint16_t color) {
        if (x >= 0 && y >= 0 && x < width && y < height) {
            buffer[x][y] = color;
        }
    }

    void drawPixel(int16_t x, int16_t y, uint16_t color) {
        writePixel(x, y, color);
    }

    void writeFastHLine(int16_t x, int16_t y, int16_t size, uint16_t color) {
        for (int16_t i = x; i < x + size; i++) {
            writePixel(i, y, color);
        }
    }

    void writeFastVLine(int16_t x, int16_t y, int16_t size, uint16_t color) {
        for (int16_t j = y; j < y + size; j++) {
            writePixel(x, j, color);
        }
    }

    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
        for (int16_t j = y; j < y + h; j++) {
            writeFastHLine(x, j, w, color);
        }
    }

    void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
        writeFastHLine(x, y, w, color);
        writeFastVLine(x, y, h, color);
        writeFastHLine(x, y + h - 1, w, color);
        writeFastVLine(x + w - 1, y, h, color);
    }

    uint16_t Color333(uint8_t r, uint8_t g, uint8_t b) {
        return ((r & 0x7) << 13) | ((r & 0x6) << 10) | ((g & 0x7) << 8) |
               ((g & 0x7) << 5) | ((b & 0x7) << 2) | ((b & 0x6) >> 1);
    }

    void writeLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
        int16_t steep = abs(y1 - y0) > abs(x1 - x0);
        if (steep) {
            _swap_int16_t(x0, y0);
            _swap_int16_t(x1, y1);
        }

        if (x0 > x1) {
            _swap_int16_t(x0, x1);
            _swap_int16_t(y0, y1);
        }

        int16_t dx = x1 - x0;
        int16_t dy = abs(y1 - y0);

        int16_t err = dx / 2;
        int16_t ystep = (y0 < y1) ? 1 : -1;

        for (; x0 <= x1; x0++) {
            if (steep) {
                writePixel(y0, x0, color);
            } else {
                writePixel(x0, y0, color);
            }
            err -= dy;
            if (err < 0) {
                y0 += ystep;
                err += dx;
            }
        }
    }

    void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color) {
        if (x0 == x1) {
            if (y0 > y1) {
                _swap_int16_t(y0, y1);
            }
            writeFastVLine(x0, y0, y1 - y0 + 1, color);
        } else if (y0 == y1) {
            if (x0 > x1) {
                _swap_int16_t(x0, x1);
            }
            writeFastHLine(x0, y0, x1 - x0 + 1, color);
        } else {
            writeLine(x0, y0, x1, y1, color);
        }
    }

    void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color) {
        int16_t f = 1 - r;
        int16_t ddF_x = 1;
        int16_t ddF_y = -2 * r;
        int16_t x = 0;
        int16_t y = r;

        writePixel(x0, y0 + r, color);
        writePixel(x0, y0 - r, color);
        writePixel(x0 + r, y0, color);
        writePixel(x0 - r, y0, color);

        while (x < y) {
            if (f >= 0) {
                y--;
                ddF_y += 2;
                f += ddF_y;
            }
            x++;
            ddF_x += 2;
            f += ddF_x;

            writePixel(x0 + x, y0 + y, color);
            writePixel(x0 - x, y0 + y, color);
            writePixel(x0 + x, y0 - y, color);
            writePixel(x0 - x, y0 - y, color);
            writePixel(x0 + y, y0 + x, color);
            writePixel(x0 - y, y0 + x, color);
            writePixel(x0 + y, y0 - x, color);
            writePixel(x0 - y, y0 - x, color);
        }
    }

    uint16_t ColorHSV(long hue, uint8_t sat, uint8_t val, bool gflag) {
        uint8_t r, g, b, lo;
        uint16_t s1, v1;

        // Hue
        hue %= 1536;
        if (hue < 0) {
            hue += 1536;
        }
        lo = hue & 255;

        switch (hue >> 8) {
            case 0:  r = 255;      g = lo;       b = 0;        break;
            case 1:  r = 255 - lo; g = 255;      b = 0;        break;
            case 2:  r = 0;        g = 255;      b = lo;       break;
            case 3:  r = 0;        g = 255 - lo; b = 255;      break;
            case 4:  r = lo;       g = 0;        b = 255;      break;
            default: r = 255;      g = 0;        b = 255 - lo; break;
        }

        // Saturation
        s1 = sat + 1;
        r = 255 - (((255 - r) * s1) >> 8);
        g = 255 - (((255 - g) * s1) >> 8);
        b = 255 - (((255 - b) * s1) >> 8);

        // Brightness
        v1 = val + 1;
        r = (r * v1) >> 8;
        g = (g * v1) >> 8;
        b = (b * v1) >> 8;

        // RGB565
        return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3);
    }

    void startWrite() {
    }

    void endWrite() {
    }

    void setTextColor(uint16_t color) {
        textColor = color;
    }

    void setTextSize(uint8_t size) {
        textSize = size;
    }

    void setTextWrap(bool wrap) {
        textWrap = wrap;
    }

    void getTextBounds(const String& text, int16_t x, int16_t y, int16_t* x1, int16_t* y1, uint16_t* w, uint16_t* h) {
        *x1 = x;
        *y1 = y;
        *w = text.length() * charWidth * textSize;
        *h = charHeight * textSize;
    }

    void print(char character) {
        if (character == '\n') {
            newLine();
        } else if (character != '\r') {
            if (textWrap && (cursorX + charWidth * textSize) > width) {
                newLine();
            }
            drawChar(cursorX, cursorY, (unsigned char)character);
            cursorX += charWidth * textSize;
        }
    }

    void print(const char* text) {
        for (; *text != '\0'; text++) {
            print(*text);
        }
    }

    void print(const String& text) {
        print(text.c_str());
    }

    uint16_t buffer[width][height];

private:
    void newLine() {
        cursorX = 0;
        cursorY += charHeight * textSize;
    }

    void drawChar(int16_t x, int16_t y, unsigned char character) {
        unsigned int index = character;
        if (index >= 176) {
            index++;  //classic charset of Adafruit GFX skips a character
        }
        if ((index + 1) * glyphWidth > sizeof(glcdFont)) {
            return;
        }

        for (int i = 0; i < glyphWidth; i++) {
            uint8_t column = glcdFont[index * glyphWidth + i];
            for (int j = 0; j < charHeight; j++, column >>= 1) {
                if (column & 1) {
                    fillRect(x + i * textSize, y + j * textSize, textSize, textSize, textColor);
                }
            }
        }
    }

    // Cell of a character of the default font, spacing included
    static const int charWidth = 6;
    static const int charHeight = 8;
    static const int glyphWidth = 5;

    int16_t cursorX = 0;
    int16_t cursorY = 0;
    uint16_t textColor = 0xFFFF;
    uint8_t textSize = 1;
    bool textWrap = false;  //the firmware turns wrapping off in setup()
};

static RGBmatrixPanel matrix;

#endif //SIM_MATRIX_H
