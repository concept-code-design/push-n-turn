#define NEO_RGB                        // type of pixel: NEO_GRB or NEO_RGB
#define NUM_SWITCHES   7
#define NEO_COUNT      7
#define ENCODER_NEO    6 // count starts at 0, so this one is 7th
#define LEDBUF (NEO_COUNT*3)

// hardware
#define ENCODER_A     34
#define ENCODER_B     30
#define ENCODER_BTN   33 // also part of the switches array in last position
#define PROGBOOT_BTN  33
#define PIN_NEO       34 
static uint8_t SWITCHES[NUM_SWITCHES] = {11, 17, 16, 15, 14, 32, ENCODER_BTN};

// --- Device Info ---
#define INSTRUMENT_TYPE 63
#define FW_VERSION 10

// program flow
#define NOTE          1
#define CC_TOGGLE     2
#define CC_MOMENTARY  3
#define ENCODER       4
#define MIDICHANNEL   5
#define ENCODERSTEPS  6

#define PLAY_MODE 0
#define PROG_MODE 1
#define PROG_DONE 2
