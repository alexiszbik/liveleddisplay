
#ifndef COLOR_H
#define COLOR_H

#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)

#define MATRIX_CLK 8
#define MATRIX_OE 9
#define MATRIX_LAT 10
#define MATRIX_A A0
#define MATRIX_B A2
#define MATRIX_C A1

#include <RGBmatrixPanel.h>
extern RGBmatrixPanel matrix;

static inline void matrixShow() {
  matrix.swapBuffers(false);
}

#elif defined(ARDUINO_SAMD_ZERO)

#include <Adafruit_Protomatter.h>
extern Adafruit_Protomatter matrix;

static inline void matrixShow() {
  matrix.show();
}

#else  // for testing local

#include "../Source/Matrix.h"

static inline void matrixShow() {
  matrix.show();
}

#endif

#define displayW 64
#define displayHalfW 32
#define displayH 16
#define displayHalfH 8

#if defined(ARDUINO_SAMD_ZERO)
#define COLOR(r, g, b) matrix.color565(r * 35, g * 35, b * 35)
#define HSV(h, s, v) matrix.colorHSV(h * 42, s, v)
#else
#define COLOR(r, g, b) matrix.Color333(r, g, b)
#define HSV(h, s, v) matrix.ColorHSV(h, s, v, true)
#endif

typedef uint16_t color_t;

static inline color_t clearColor() {
  return 0;
}

static inline void clearScreen() {
  matrix.fillScreen(clearColor());
}

static inline void fillWhiteScreen() {
  matrix.fillScreen(COLOR(7, 7, 7));
}

#endif  // COLOR_H