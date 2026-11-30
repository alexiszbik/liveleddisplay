#ifndef SIM_ARDUINO_SHIM_H
#define SIM_ARDUINO_SHIM_H

// Subset of the Arduino API used by the scenes, for host builds (JUCE test app, WebAssembly)

#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "ArduinoString.h"

typedef uint8_t byte;

#define PI 3.1415926535897932384626433832795
#define TWO_PI 6.283185307179586476925286766559

// Flash storage does not exist on the host : data is read straight from RAM
#define PROGMEM
#define pgm_read_word(address) (*(address))

static inline const char* F(const char* text) {
    return text;
}

template <typename A, typename B>
static inline auto min(A a, B b) -> decltype(a < b ? a : b) {
    return a < b ? a : b;
}

// --- Clock : the host pushes the current time before rendering a frame ---

static unsigned long simMillis = 0;

static inline void setMillis(unsigned long ms) {
    simMillis = ms;
}

static inline unsigned long millis() {
    return simMillis;
}

// --- Random : xorshift32, the state must never be 0 ---

static uint32_t simRandomState = 0x9E3779B9;

static inline void randomSeed(unsigned long seed) {
    if (seed != 0) {
        simRandomState = (uint32_t)seed;
    }
}

static inline long random(long max) {
    if (max <= 0) {
        return 0;
    }
    simRandomState ^= simRandomState << 13;
    simRandomState ^= simRandomState >> 17;
    simRandomState ^= simRandomState << 5;
    return simRandomState % max;
}

#endif //SIM_ARDUINO_SHIM_H
