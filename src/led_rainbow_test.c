// ======== LED rainbow test (build env: push61_rainbow) ========
// Shows pure red, green and blue (1.5 s each), then cycles every pixel once through
// the colour wheel (about 2.5 s), each pixel a little further along than the one
// before, and repeats. Checks the LEDs, their colour order and the data chain. USB stays up, so a normal upload or
// the boot key brings back the MIDI firmware.
#include "firmware.h"

#ifdef LED_RAINBOW_TEST

static __xdata uint8_t hue = 0;
static __xdata uint8_t phase = 0;      // 0 red, 1 green, 2 blue, 3 rainbow
static __xdata uint32_t lastStep = 0;
static __xdata uint32_t phaseStart = 0;

void setup(void) {
  ledsInit();
  delay(5);
  if (!digitalRead(PROGBOOT_BTN)) enterBootloader();
  USBInit();
}

void loop(void) {
  uint8_t i;
  if (phase < 3) {
    if (millis() - phaseStart >= 1500) {
      phaseStart = millis();
      phase++;
      hue = 0;
    } else {
      ledsFill(phase == 0 ? 255 : 0, phase == 1 ? 255 : 0, phase == 2 ? 255 : 0);
    }
  } else if (millis() - lastStep >= 10) {
    lastStep = millis();
    for (i = 0; i < NEO_COUNT; i++) ledWheel(i, hue + i * (256 / NEO_COUNT));
    ledsShow();
    if (++hue == 0) {                  // one full turn done
      phase = 0;
      phaseStart = millis();
    }
  }
  USBSerial_flush();
}

#endif
