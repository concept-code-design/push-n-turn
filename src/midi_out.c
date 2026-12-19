// ======== Outgoing play messages: USB and TRS MIDI out ========
// Keys and encoder send through these; config replies (midi.c) stay on USB only.
// push61 copies every message to its TRS jack: UART0 at 31250 baud, TX on P3.1.
#include "firmware.h"

#if HAS_TRS_MIDI
static void trsSend(uint8_t status, uint8_t d1, uint8_t d2) {
  Serial0_write(status);
  Serial0_write(d1);
  Serial0_write(d2);
}
#endif

void midiOutInit(void) {
#if HAS_TRS_MIDI
  Serial0_begin(31250);         // 24 MHz / 16 / 31250 = 48: exact
  REN = 0;                      // RX pin P3.0 is encoder B, don't receive
#endif
}

void midiNoteOn(uint8_t ch, uint8_t note, uint8_t vel) {
  sendNoteOn(ch, note, vel);
#if HAS_TRS_MIDI
  trsSend(0x90 | ch, note, vel);
#endif
}

void midiNoteOff(uint8_t ch, uint8_t note) {
  sendNoteOff(ch, note);
#if HAS_TRS_MIDI
  trsSend(0x80 | ch, note, 0);
#endif
}

void midiCC(uint8_t ch, uint8_t num, uint8_t val) {
  sendCtlChange(ch, num, val);
#if HAS_TRS_MIDI
  trsSend(0xB0 | ch, num, val);
#endif
}
