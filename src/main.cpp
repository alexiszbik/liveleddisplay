#include <Arduino.h>
#include <MIDI.h>

#include "ColorsAndMatrix.h"
#include "RunMode.h"
#include "Palette.h"
#include "program/ProgramLoader.h"
#include "program/SquareDrops.h"

#define CVCLOCK A5
#define DISPLAY_SWITCH A4

Scene* scene = NULL;
byte currentProgram = 0;

bool isPlaying = false;
byte midiTick = 0;

MIDI_CREATE_DEFAULT_INSTANCE();

void handleNoteOn(byte channel, byte note, byte velocity);
void handleProgramChange(byte channel, byte program);
void applyProgramChange(byte program, bool forceReload, bool useDefaultIfUnknown = true);
void handleStart();
void handleStop();
void handleClock();

void setup() {
  Serial.begin(9600);

  matrix.begin();

  MIDI.setHandleNoteOn(handleNoteOn);
  MIDI.setHandleProgramChange(handleProgramChange);
  MIDI.setHandleStart(handleStart);
  MIDI.setHandleStop(handleStop);
  MIDI.setHandleClock(handleClock);
  MIDI.turnThruOff();
  MIDI.begin(16);

  delay(500);

  matrix.println("YMNK live LED matrix");

  matrixShow();
  matrix.setTextWrap(false);

  delay(2000);

  clearScreen();
  matrixShow();
  scene = new SquareDrops(new RainbowPalette(), SquareDrops::randomOnce);
}

void handleStart() {
  isPlaying = true;
  midiTick = 0;
}

void handleStop() {
  clearScreen();
  isPlaying = false;
  matrixShow();
}

void handleNoteOn(byte channel, byte note, byte velocity) {
  if (velocity > 0) {
    scene->midiNote(note);
  }
}

void handleClock() {
  if (midiTick % 6 == 0) {
    scene->midiSync();
  }
  midiTick = (midiTick + 1) % 96;
}

void applyProgramChange(byte program, bool forceReload, bool useDefaultIfUnknown) {
  if (!forceReload && program == currentProgram) {
    return;
  }

  Scene* next = loadSceneForProgram(program);
  if (next == NULL && useDefaultIfUnknown) {
    next = new SquareDrops(new RainbowPalette(), SquareDrops::randomOnce);
  }
  if (next == NULL) {
    return;
  }

  delete scene;
  scene = next;
  scene->prepareFrame();
  currentProgram = program;
}

void handleProgramChange(byte channel, byte program) {
  applyProgramChange(program, false);
}

bool cvInState = false;
long syntheticClockTimer = 0;
long stressTestTimer = 0;
byte stressTestProgram = 0;

void loop() {
  for (byte i = 0; i < 8; i++) {
    MIDI.read();
  }

  if (kRunMode == RunMode::DebugScreen) {
    fillWhiteScreen();
    matrixShow();
    cvInState = digitalRead(CVCLOCK);
    return;
  }

  bool newCvInState = digitalRead(CVCLOCK);
  bool tick = newCvInState && !cvInState;

  if (runModeUsesSyntheticClock(kRunMode)) {
    unsigned long now = millis();
    if ((now - syntheticClockTimer) > kDebugTickIntervalMs) {
      tick = true;
      syntheticClockTimer = now;
    }
  }

  if (kRunMode == RunMode::StressTest) {
    unsigned long now = millis();
    if ((now - stressTestTimer) > kStressTestProgramIntervalMs) {
      applyProgramChange(stressTestProgram, true, false);
      stressTestProgram = advanceStressTestProgram(stressTestProgram);
      stressTestTimer = now;
    }
  }

  if (scene == NULL) {
    return;
  }

  scene->tick(tick);

  if (isPlaying || runModeAlwaysShowFrame(kRunMode)) {
    scene->showFrame();
    matrixShow();
  }

  cvInState = newCvInState;
}