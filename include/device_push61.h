// ===================================================================================
// Push&Turn 61: 6 keys + rotary encoder with push button, 7 LEDs, TRS MIDI out
// ===================================================================================
// Pin numbers are ch55xduino style: port * 10 + bit, e.g. 33 = P3.3.
// Hardware: hardware/pnt61-trs (push-n-turn61MKv5)
#pragma once

#define INSTRUMENT_TYPE   61                // reported via config query CC102=44

// USB product string (UTF-16LE, one 0x00 after each character) and its length
#define USB_PRODUCT_CHARS 'P',0,'u',0,'s',0,'h',0,'&',0,'T',0,'u',0,'r',0,'n',0,'-',0,'6',0,'1',0
#define USB_PRODUCT_LEN   12

// Keys 1-6 (SW1-SW6, left to right) sit in a 2 x 3 diode matrix: columns P3.2 / P1.4
// are read with pull-ups, rows P1.5 / P1.6 / P1.7 are pulled low one at a time.
// Key 7 is the encoder push button on P3.3 (direct, NO_ROW).
#define NUM_KEYS          7
#define KEY_PINS          {32, 14, 32, 14, 32, 14, 33}
#define KEY_ROWS          {15, 15, 16, 16, 17, 17, NO_ROW}
#define PROGBOOT_BTN      33                // hold while plugging in -> USB bootloader
                                            // (SW8 on the board is the chip's own boot button)

// Rotary encoder on P1.1 / P3.0
#define HAS_ENCODER       1
#define ENCODER_A         11
#define ENCODER_B         30

// NeoPixels: one above each key, the 7th above the encoder (shows its value)
#define NEO_COUNT         7
#define NEO_PORT          3                 // data on P3.4
#define NEO_BIT           4
#define ENCODER_NEO       6
#define NEO_SET_PIXEL     set_pixel_for_BGR_LED   // these 3535 pixels take B, G, R
                                                  // (checked with push61_rainbow)

// MIDI out on a 3.5 mm TRS jack (type A) from UART0 TX, P3.1
#define HAS_TRS_MIDI      1

// Factory defaults (used on a blank chip or after a factory reset)
#define DEFAULT_TYPES     {NOTE, NOTE, NOTE, NOTE, NOTE, NOTE, CC_TOGGLE}
#define DEFAULT_DATA      {60, 62, 64, 65, 67, 69, 20}
#define DEFAULT_ENC_CC    21
#define DEFAULT_ENC_STEPS 2
