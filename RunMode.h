#ifndef RUN_MODE_H
#define RUN_MODE_H

#include <Arduino.h>

enum class RunMode : byte {
  Normal = 0,
  Debug,
  DebugScreen,
  StressTest
};

// Select runtime behavior here (replaces the former debug / debugScreen booleans).
constexpr RunMode kRunMode = RunMode::StressTest;

constexpr unsigned long kDebugTickIntervalMs = 120;
constexpr unsigned long kStressTestProgramIntervalMs = 2000;

// MIDI program numbers that map to a dedicated scene (same order as handleProgramChange cases).
static const byte kStressTestPrograms[] PROGMEM = {
    2, 4, 5, 6, 7, 8, 9, 10, 15, 16, 17, 18, 19, 20, 22, 23, 24, 25, 26, 27,
    28, 29, 30, 31, 32, 35, 36, 40, 42, 43, 44, 45, 46, 47, 50, 51, 52, 53, 54,
    59, 64, 65, 67, 68, 70, 71, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90};

constexpr byte kStressTestProgramCount =
    sizeof(kStressTestPrograms) / sizeof(kStressTestPrograms[0]);

inline bool runModeUsesSyntheticClock(RunMode mode) {
  return mode == RunMode::Debug || mode == RunMode::StressTest;
}

inline bool runModeAlwaysShowFrame(RunMode mode) {
  return runModeUsesSyntheticClock(mode);
}

#endif