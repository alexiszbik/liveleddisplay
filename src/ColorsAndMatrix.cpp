#include "ColorsAndMatrix.h"

#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)

RGBmatrixPanel matrix(MATRIX_A, MATRIX_B, MATRIX_C, MATRIX_CLK, MATRIX_LAT, MATRIX_OE,
                        false);

#elif defined(ARDUINO_SAMD_ZERO)

uint8_t rgbPins[] = {2, 3, 4, 5, 6, 7};
uint8_t addrPins[] = {A0, A2, A1};
uint8_t clockPin = 8;
uint8_t latchPin = 10;
uint8_t oePin = 9;

Adafruit_Protomatter matrix(64, 4, 1, rgbPins, 3, addrPins, clockPin, latchPin, oePin, true);

#endif