#include <Arduino.h>
#include <MIDI.h>

#include "ColorsAndMatrix.h"
#include "SceneArena.h"
#include "RunMode.h"
#include "Palette.h"
#include "SceneLoader.h"

#define CVCLOCK A5
#define DISPLAY_SWITCH A4

Scene* scene = NULL;
byte currentSceneNumber = 0;

bool isPlaying = false;
byte midiTick = 0;

MIDI_CREATE_DEFAULT_INSTANCE();

static void commitScene(byte sceneNumber) {
  scene->prepareFrame();
  currentSceneNumber = sceneNumber;
  scene->showFrame();
  matrixShow();
}

void applySceneChange(byte sceneNumber) {
  if (sceneNumber == currentSceneNumber) {
    return;
  }

  Scene* next = NULL;
  {
    SceneArena::Guard arena;
    next = loadScene(sceneNumber);
  }

  delete scene;
  scene = next;
  commitScene(sceneNumber);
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

void handleProgramChange(byte channel, byte program) {
  applySceneChange(program);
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
  commitScene(0);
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
      applySceneChange(stressTestSceneNumber);
      stressTestSceneNumber = advanceStressTestSceneNumber(stressTestSceneNumber);
      stressTestTimer = now;
    }
  }

  scene->tick(tick);

  if (isPlaying || runModeAlwaysShowFrame(kRunMode)) {
    scene->showFrame();
    matrixShow();
  }

  cvInState = newCvInState;
}