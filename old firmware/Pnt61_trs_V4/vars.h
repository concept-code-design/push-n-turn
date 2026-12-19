
#define INSTRUMENT_TYPE 61 // this is a 6 + 1
#define FW_VERSION    10

#define NOTE          1
#define CC_TOGGLE     2
#define CC_MOMENTARY  3
#define ENCODER_R     4
#define MIDICHANNEL   5
#define ENCODERSTEPS  6

#define PLAY_MODE 0
#define PROG_MODE 1
#define PROG_DONE 2
__xdata uint8_t currentMode = PLAY_MODE;


#define NEO_COUNT     7
#define NUM_SWITCHES  6
#define PIN_NEO       34
#define ENCODER_A     11
#define ENCODER_B     30
#define ENCODER_BTN   33
#define PROGBOOT_BTN  33

#define ENCODER_NEO   6

#define LEDBUF (NEO_COUNT*3)
__xdata uint8_t ledData[LEDBUF];
__xdata static int r, g, b;
__xdata static int colors[NUM_SWITCHES];

__xdata uint8_t MIDI_CHANNEL = 1;
__xdata uint8_t encStepSize  = 1;
__xdata uint8_t encoderCC = 50;
__xdata uint8_t encoderBut = 51;
__xdata uint8_t encoderCHANNEL = 1;

//static uint8_t CCs[NUM_SWITCHES] = {36, 37, 38, 31, 31, 40, 41};

__xdata uint8_t TYPE[NUM_SWITCHES] = {CC_TOGGLE, CC_MOMENTARY, CC_TOGGLE, CC_MOMENTARY, CC_TOGGLE, CC_MOMENTARY};
__xdata uint8_t DATA[NUM_SWITCHES] = {36, 37, 38, 31, 40, 41}; 
__xdata uint8_t VALon[NUM_SWITCHES] = {127,127,127,127, 127,127};
__xdata uint8_t VALoff[NUM_SWITCHES] = {0,0,0,0,0,0};
#define DEBOUNCE_DELAY  5         // Debounce time in ms

unsigned long lastDebounceTime[NUM_SWITCHES] = {0, 0, 0, 0, 0, 0};
bool toggleState[NUM_SWITCHES] = {0, 0, 0, 0, 0, 0};
//SCAN LINES
//Output Pins. Set to low to scan that line

#define COL_1 32
#define COL_2 14

//Input Pins. Pull High (When reading is low = pressed)
#define ROW_1 15
#define ROW_2 16
#define ROW_3 17
__xdata uint8_t led[7] = {0, 2, 4, 1, 3, 5, 6};


///////////////// RUNTIME ///////////////
const int readColSeq[2] = { COL_1, COL_2};
const int scanRowSeq[3] = {ROW_1, ROW_2, ROW_3};
int keyPressState[3][3] = {
  {true,true, true},
  {true,true, true},
  {true,true, true}
};

