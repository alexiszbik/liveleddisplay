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
constexpr unsigned long kStressTestSceneIntervalMs = 2000;

// Scene numbers from MIDI Program Change (0..127); stress test wraps 127 → 0.
constexpr byte kMidiSceneNumberMax = 127;

inline byte advanceStressTestSceneNumber(byte sceneNumber) {
  return (byte)((sceneNumber + 1) % (kMidiSceneNumberMax + 1));
}

inline bool runModeUsesSyntheticClock(RunMode mode) {
  return mode == RunMode::Debug || mode == RunMode::StressTest;
}

inline bool runModeAlwaysShowFrame(RunMode mode) {
  return runModeUsesSyntheticClock(mode);
}

#endif