
// // Encoder variables
// __xdata uint8_t encValue = 0;
// __xdata uint8_t encState = 0; // current 2-bit state
// __xdata int8_t encDelta = 0;  // movement accumulator

// // Gray code transition table: prev << 2 | curr → -1, 0, +1, or error
// const int8_t encTransitions[16] = {
//   0,  -1,   1,   0,
//   1,   0,   0,  -1,
//  -1,   0,   0,   1,
//   0,   1,  -1,   0
// };

// void init_ENCODER() {
//     pinMode(ENCODER_A, INPUT_PULLUP);
//     pinMode(ENCODER_B, INPUT_PULLUP);
//     uint8_t valA = digitalRead(ENCODER_A);
//     uint8_t valB = digitalRead(ENCODER_B);
//     encState = (valA << 1) | valB; // Initial encoder state
// }

// void encoderUpdate() {
// //  pinMode(ENCODER_A, INPUT_PULLUP);
//     uint8_t valA = digitalRead(ENCODER_A);
//     uint8_t valB = digitalRead(ENCODER_B);
//     uint8_t newState = (valA << 1) | valB;

//     uint8_t index = (encState << 2) | newState;
//     int8_t movement = encTransitions[index];

//     encState = newState;

//     if (movement != 0) {
//         encDelta += movement;

//         if (encDelta >= 4) {
//             if (encValue < 127) encValue = encValue + encStepSize;
//             if (encValue > 126) encValue = 127;
//               midiCC( ROTARY, encValue);
//             NEO_Wheel(ENCODER_NEO, encValue / 2, 1);
//             encDelta = 0;
//         } else if (encDelta <= -4) {
//             if (encValue > 0) encValue = encValue - encStepSize;
//             if (encValue < 1) encValue = 0;
//               midiCC( ROTARY, encValue);

//             NEO_Wheel(ENCODER_NEO, encValue / 2, 1);
//             encDelta = 0;
//         }
//     }
// }

#define ENCODER_A     11
#define ENCODER_B     30
#define ENCODER_BTN   33

uint8_t RotaryPos = 0; 
int8_t OUTA = 11;
uint8_t OUTB = 30;
uint8_t SW = 33;

uint8_t sw_prev = 0;
enum {RSTAT_SETTLED=0, RSTAT_A, RSTAT_AB, RSTAT_B, RSTAT_FULL};
uint8_t stat_prev = RSTAT_SETTLED;
uint8_t stat_seen[4] = {0};


void init_ENCODER() {
  pinMode(OUTA, INPUT_PULLUP);
  pinMode(OUTB, INPUT_PULLUP);
  pinMode(SW, INPUT_PULLUP);
}

void encoderUpdate() {
  uint8_t a = digitalRead(OUTA) ? 0 : 1;
  uint8_t b = digitalRead(OUTB) ? 0 : 1;
  uint8_t sw = digitalRead(SW) ? 0 : 1;
  uint8_t status = (a && b) ? RSTAT_AB:
                          a ? RSTAT_A:
                          b ? RSTAT_B:
                  stat_prev ? RSTAT_FULL:
                              RSTAT_SETTLED;

  if(a && b) {
    stat_seen[RSTAT_AB] = 1;
  }
  else if(a) {
    stat_seen[RSTAT_A] = 1;
  }
  else if(b) {
    stat_seen[RSTAT_B] = 1;
  }

  if(sw_prev != sw) {
    if(sw) {
      //USBSerial_println("Rotary encoder pressed");
     midiCC(encoderBut, 127); 
    }
    else {
      //USBSerial_println("Rotary encoder released");
      midiCC(encoderBut, 0);
    }
  }

  if(status == RSTAT_FULL && stat_prev == RSTAT_A && stat_seen[RSTAT_B] && stat_seen[RSTAT_AB]) {

         if (RotaryPos > 0) RotaryPos = RotaryPos - encStepSize;
     if (RotaryPos < 1) RotaryPos = 0;
      midiencoderCC(encoderCC, RotaryPos); 
    //USBSerial_println("Rotary encoder finished clockwise move");
     memset(stat_seen, 0, sizeof(stat_seen));
    status = RSTAT_SETTLED;
  }
  else if(status == RSTAT_FULL && stat_prev == RSTAT_B && stat_seen[RSTAT_A] && stat_seen[RSTAT_AB]) {
    if (RotaryPos < 127) RotaryPos = RotaryPos + encStepSize;
    if (RotaryPos > 126) RotaryPos = 127;
      midiencoderCC(encoderCC, RotaryPos);
   
    //USBSerial_println("Rotary encoder finished counter clockwise move");
    memset(stat_seen, 0, sizeof(stat_seen));
    status = RSTAT_SETTLED;
  }
  else if(status == RSTAT_FULL) {
    USBSerial_println("Rotary encoder got back to starting position");
    memset(stat_seen, 0, sizeof(stat_seen));
    status = RSTAT_SETTLED;
  }

  stat_prev = status;
  sw_prev = sw;
}