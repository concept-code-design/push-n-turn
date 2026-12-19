void check_PROGBOOT_REQUEST();
void init_PINS();
void init_ENCODER();
void readEEPROM();
void writeEEProm();

void init_NEO();
void NEO_clearAll();
void NEO_update();
void NEO_clearPixel(uint8_t);
void NEO_writeColor(uint8_t, uint8_t,uint8_t,uint8_t);
void indicatorUpdate(uint8_t pixel, uint8_t color, uint8_t state);
void NEO_Wheel(int, int, bool);

void midiNoteON(uint8_t);
void midiNoteOFF(uint8_t);
void midiCC(uint8_t controller, uint8_t value);
void onCTLChange(uint8_t ch, uint8_t note, uint8_t vel);
void midiCCoff(uint8_t controller);
void midiencoderCC(uint8_t controller, uint8_t value);

void handleSwitch(uint8_t);
///////////////// FUNC PROTOTYPES ///////////////
void HandleKeyPressEvents(int row, int col, bool previousState, bool currentState);
void PressNumericAsKeypad(char in);
void updateSwitchStatus();
bool readKeyPress(int colNumber);
void encoderUpdate();
//void encoderButton();

