// ===================================================================================
// Project:   Pushg & Turn 61 - TRS  (63)
// Version:   v1.0
// Year:      2025
// Author:    Ronald Leenes
// Github:    https://github.com/concept-code-design
// License:   GNU AGPL v3.0 license
// ===================================================================================
//
// Description:
// ------------
// Firmware for the Push-n-Turn MIDI 61 - TRS controller
// building on mimuz-ch55x MIDI library for CH55x chips.
// Output via TRS-MIDI and USB-midi.
//
/*

cd /Users/ronald/Documents/Development/GitHub/Concept\&Code/PnT61_trs_V4/programmer/isp55e0
./isp55e0 --data-dump eeprom.dat
./isp55e0 --data-flash notes.dat 
*/


// firmware upload
// "/Users/ronald/Library/Arduino15/packages/CH55xDuino/tools/MCS51Tools/2023.10.10/macosx/vnproch55x" -r 2 -t CH552 -c 3 "/Users/ronald/Library/Caches/arduino/sketches/5ADAFF0883E912F9CDDDBEC84DBC4C74/BehringerSmol.ino.hex"
//#include "const.h"
#include "proto.h"
#include "config.h"
#include "vars.h"
#include "colors.h"
#include "mimuz-ch55x.h"
#include <WS2812.h>


#ifndef USER_USB_RAM
#error "This sketch needs to be compiled with a USER USB setting"
#endif

void setup() {
    Serial0_begin(31250);

  init_PINS();
  init_ENCODER();
  check_PROGBOOT_REQUEST();
  readEEPROM();
  init_NEO();
  USBInit();
  setHdlCtlChange(onCTLChange);
}

void loop() {
  encoderUpdate();
  updateSwitchStatus();
    processMidiMessage();
  USBSerial_flush();

}
