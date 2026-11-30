
#define CVCLOCK A5
#define DISPLAY_SWITCH A4

#include <MIDI.h>

#include "ColorsAndMatrix.h"

#include "SceneFactory.h"

#define PINK_P new Palette(8, 7, 0, 7)

//note : PROGMEM don't do shit here
Scene* scene = NULL;
byte currentProgram = 0;

bool isPlaying = false;
byte midiTick = 0;

MIDI_CREATE_DEFAULT_INSTANCE();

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

  matrix.println("YMNK live LED matrix");  // Default text color is white

  matrix.show();

  matrix.setTextWrap(false);

  delay(2000);

  // AFTER DRAWING, A show() CALL IS REQUIRED TO UPDATE THE MATRIX!

  clearScreen();
  matrix.show();
  //scene = new Circles(redPalette(), true);
  scene = new SquareDrops(new RainbowPalette(), SquareDrops::randomOnce);
  //scene = new Osc(new Palette(COLOR(0,0,7), COLOR(0,7,7), COLOR(7,7,7)));
  //scene = new Osc(new Palette(COLOR(0,7,7)));
}

void handleStart() {
  isPlaying = true;
  midiTick = 0;
}

void handleStop() {
  clearScreen();
  isPlaying = false;
  matrix.show();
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
  midiTick = midiTick + 1;
  midiTick = midiTick % 96;
}

void handleProgramChange(byte channel, byte program) {
  if (program != currentProgram) {

    delete scene;
    scene = createScene(program);
    scene->prepareFrame();

    currentProgram = program;
  }
}

bool cvInState = false;
bool debug = true;
long debugTimer = 0;

void loop() {

  for (byte i = 0; i < 8; i++) {
    MIDI.read();
  }

  bool newCvInState = digitalRead(CVCLOCK);

  bool tick = newCvInState && !cvInState;

  if (debug) {
    long newTimer = millis();
    if ((newTimer - debugTimer) > 120) {
      tick = true;
      debugTimer = newTimer;
    }
  }

  scene->tick(tick);

  if (isPlaying || debug) {
    scene->showFrame();
    matrix.show();
  }

  cvInState = newCvInState;
}
