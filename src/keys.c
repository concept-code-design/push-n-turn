// ======== Keys: debounce + MIDI ========
#include "firmware.h"
#include "colors.h"

#define DEBOUNCE_MS 5

static __code uint8_t keyPins[NUM_KEYS] = KEY_PINS;
#ifdef KEY_ROWS
// Matrix keys (push61): the key's row is pulled low while its column pin is read.
// Rows are quasi-bidirectional (INPUT_PULLUP), so writing LOW drives them and
// writing HIGH returns them to the weak pull-up; the diodes stop ghosting.
static __code uint8_t keyRows[NUM_KEYS] = KEY_ROWS;
#endif

static __xdata uint8_t lastReading[NUM_KEYS];
static __xdata uint8_t keyState[NUM_KEYS];
static __xdata uint8_t toggleState[NUM_KEYS];
static __xdata uint32_t lastChange[NUM_KEYS];

void keysInit(void) {
  uint8_t i;
  for (i = 0; i < NUM_KEYS; i++) {
    pinMode(keyPins[i], INPUT_PULLUP);
#ifdef KEY_ROWS
    if (keyRows[i] != NO_ROW) {
      pinMode(keyRows[i], INPUT_PULLUP);
      digitalWrite(keyRows[i], HIGH);
    }
#endif
  }
  keysReset();
}

// Forget held/toggled state (after programming the key types may have changed).
void keysReset(void) {
  uint8_t i;
  for (i = 0; i < NUM_KEYS; i++) {
    lastReading[i] = HIGH;
    keyState[i] = HIGH;
    toggleState[i] = 0;
    lastChange[i] = 0;
  }
}

static uint8_t keyRead(uint8_t i) {
#ifdef KEY_ROWS
  uint8_t r;
  if (keyRows[i] != NO_ROW) {
    digitalWrite(keyRows[i], LOW);
    delayMicroseconds(5);
    r = digitalRead(keyPins[i]);
    digitalWrite(keyRows[i], HIGH);
    return r;
  }
#endif
  return digitalRead(keyPins[i]);
}

static void keyPressed(uint8_t i) {
  switch (keyType[i]) {
    case NOTE:
      midiNoteOn(midiChannel, keyData[i], noteVelocity);
      ledSet(i, COLOR_NOTE);
      break;
    case CC_TOGGLE:
      toggleState[i] = !toggleState[i];
      midiCC(midiChannel, keyData[i], toggleState[i] ? 127 : 0);
      if (toggleState[i]) ledSet(i, COLOR_TOGGLE); else ledSet(i, 0, 0, 0);
      break;
    case CC_MOMENTARY:
      midiCC(midiChannel, keyData[i], 127);
      ledSet(i, COLOR_MOMENTARY);
      break;
  }
  ledsShow();
}

static void keyReleased(uint8_t i) {
  switch (keyType[i]) {
    case NOTE:
      midiNoteOff(midiChannel, keyData[i]);
      break;
    case CC_MOMENTARY:
      midiCC(midiChannel, keyData[i], 0);
      break;
    default:
      return;                     // toggle: nothing on release
  }
  ledSet(i, 0, 0, 0);
  ledsShow();
}

void keysUpdate(void) {
  uint8_t i, reading;
  uint32_t now = millis();
  for (i = 0; i < NUM_KEYS; i++) {
    reading = keyRead(i);
    if (reading != lastReading[i]) {
      lastReading[i] = reading;
      lastChange[i] = now;
    } else if (reading != keyState[i] && (now - lastChange[i]) > DEBOUNCE_MS) {
      keyState[i] = reading;
      if (currentMode != PLAY_MODE) continue;   // keys are silent while programming
      if (reading == LOW) keyPressed(i); else keyReleased(i);
    }
  }
}
