#include <Arduino.h>
#include <MIDI.h>

#include "ColorsAndMatrix.h"
#include "SceneArena.h"
#include "RunMode.h"
#include "Palette.h"
#include "scene/SceneLoader.h"
#include "scene/SquareDrops.h"

#define CVCLOCK A5
#define DISPLAY_SWITCH A4

Scene* scene = NULL;
byte currentSceneNumber = 0;

bool isPlaying = false;
byte midiTick = 0;

MIDI_CREATE_DEFAULT_INSTANCE();

void handleNoteOn(byte channel, byte note, byte velocity);
void handleProgramChange(byte channel, byte program);
void applySceneChange(byte sceneNumber, bool forceReload, bool useDefaultIfUnknown = true);
void handleStart();
void handleStop();
void handleClock();

static Scene* createDefaultScene() {
  return new SquareDrops(new RainbowPalette(), SquareDrops::randomOnce);
}

static void commitScene(byte sceneNumber) {
  scene->prepareFrame();
  currentSceneNumber = sceneNumber;
  scene->showFrame();
  matrixShow();
}

static void ensureSceneDisplayed() {
  if (scene != NULL) {
    return;
  }
  {
    SceneArena::Guard arena;
    scene = createDefaultScene();
  }
  if (scene != NULL) {
    commitScene(currentSceneNumber);
  }
}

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
  {
    SceneArena::Guard arena;
    scene = createDefaultScene();
  }
  if (scene != NULL) {
    commitScene(0);
  }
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
  if (velocity > 0 && scene != NULL) {
    scene->midiNote(note);
  }
}

void handleClock() {
  if (scene == NULL) {
    return;
  }
  if (midiTick % 6 == 0) {
    scene->midiSync();
  }
  midiTick = (midiTick + 1) % 96;
}

void applySceneChange(byte sceneNumber, bool forceReload, bool useDefaultIfUnknown) {
  if (!forceReload && sceneNumber == currentSceneNumber) {
    return;
  }

  if (!isMappedScene(sceneNumber) && !useDefaultIfUnknown) {
    return;
  }

  delete scene;
  scene = NULL;

  {
    SceneArena::Guard arena;
    if (isMappedScene(sceneNumber)) {
      scene = loadScene(sceneNumber);
    }
    if (scene == NULL && useDefaultIfUnknown) {
      scene = createDefaultScene();
    }
  }
  if (scene == NULL) {
    return;
  }

  commitScene(sceneNumber);
}

// MIDI Program Change callback (wire name kept for MIDI_Library).
void handleProgramChange(byte channel, byte program) {
  applySceneChange(program, false);
}

bool cvInState = false;
long syntheticClockTimer = 0;
long stressTestTimer = 0;
byte stressTestSceneNumber = 0;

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
    if ((now - stressTestTimer) > kStressTestSceneIntervalMs) {
      applySceneChange(stressTestSceneNumber, true, false);
      stressTestSceneNumber = advanceStressTestSceneNumber(stressTestSceneNumber);
      stressTestTimer = now;
    }
  }

  ensureSceneDisplayed();
  if (scene == NULL) {
    cvInState = newCvInState;
    return;
  }

  scene->tick(tick);

  if (isPlaying || runModeAlwaysShowFrame(kRunMode)) {
    scene->showFrame();
    matrixShow();
  }

  cvInState = newCvInState;
}