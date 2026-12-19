#include "mimuz-ch55x.h"


void midiNoteOn(uint8_t i){
  sendNoteOn(MIDI_CHANNEL, DATA[i], 127); 
    Serial0_write(0x90 | MIDI_CHANNEL);
    Serial0_write(DATA[i]);
    Serial0_write(0x7F);
}

void midiNoteOff(uint8_t i){
  sendNoteOff(MIDI_CHANNEL, DATA[i]);
    Serial0_write(0x80 | MIDI_CHANNEL);
    Serial0_write(DATA[i]);
    Serial0_write(0x00);
  NEO_clearPixel(i);
}

void midiCC(uint8_t controller, uint8_t value){
  sendCtlChange(MIDI_CHANNEL, controller, value);
    Serial0_write(0xB0 | MIDI_CHANNEL);
    Serial0_write(controller);
    Serial0_write(value);
}

void midiencoderCC(uint8_t controller, uint8_t value){
  sendCtlChange(encoderCHANNEL, controller, value);
    Serial0_write(0xB0 | encoderCHANNEL);
    Serial0_write(controller);
    Serial0_write(value);
    NEO_Wheel(ENCODER_NEO, controller/2,  1);
}



// void midiCCoff(uint8_t controller){
//   sendCtlChange(MIDI_CHANNEL, DATA[controller], 0);
//   //sendCtlChange(MIDI_CHANNEL, controller, value);
//     Serial0_write(0xB0 | MIDI_CHANNEL);
//     Serial0_write(DATA[controller]);
// //    Serial0_write(controller);
//     Serial0_write(0);
// }

// void midiRotCC(uint8_t state){
//   if (state) {
//       sendCtlChange(MIDI_CHANNEL, encoderBut, 127);
//       Serial0_write(0xB0 | MIDI_CHANNEL);
//       Serial0_write(encoderBut);
//       Serial0_write(127);
//   } else {
//           sendCtlChange(MIDI_CHANNEL, encoderBut, 0);
//       Serial0_write(0xB0 | MIDI_CHANNEL);
//       Serial0_write(encoderBut);
//       Serial0_write(0);
//   }
// }

/*
see prog.h for programming protocol

*/
void onCTLChange(uint8_t ch, uint8_t note, uint8_t vel) {
  __xdata uint8_t type = 0;
  __xdata uint8_t key = 0;

  __xdata uint8_t memoryLoc = 0;
  __xdata uint8_t memoryData = 0;


  ch = getChannel();
  note = getNote();
  vel =  getVel();

  if ((ch == 10) && (note == 102)) {
    //if (vel > 127)sendNoteOn(3, note, vel);
    switch (vel){
      case 42:
          currentMode = PROG_MODE; // enter configuration mode
          for (int i = 0; i < NEO_COUNT; i++) NEO_writeColor(i, 0, 240, 15); // RED 90
          NEO_update();
          break;
      case 43:
          //currentMode = PROG_DONE;  //configuration done
          for (int i = 0; i < NEO_COUNT; i++) NEO_writeColor(i, 240, 0, 15); // green2 250
          NEO_update();       
          readEEPROM();     // refresh all values
          delay(2000);
          NEO_clearAll();
          currentMode = PLAY_MODE;
          break;
      case 44:       // set switch mode 
          break;
      case 45:       // set CC or note             
          
          break;
      case 46:      // set value

         break;
      case 47:                  // return stepsize
        
        break;
      case 48:                // return MIDI channel
        for (int i = 0; i < NUM_SWITCHES; i++) sendCtlChange(10, ((TYPE[i]+1)*10)+i+1, DATA[i]);
        sendCtlChange(10, 105, encStepSize);
        sendCtlChange(10, 8, DATA[4]);
        break;
      case 49: // reboot in prog mode                            // update pixels
          USB_CTRL = 0;
          EA = 0;
          TMOD = 0;
          __asm lcall #BOOT_LOAD_ADDR __endasm;        break;
      default:
        break;
    }
  }
   if (currentMode == PROG_MODE) {
    /*
    in programming mode we take MemoryLocation = note, Value = key
          
    0  –  6  | modes
    16 –  23 | CC/note
    32 –  38 | On val
    48 –  54 | Off val
    64  |   MIDI_CHANNEL
    65  |   encStepSize =  eeprom_read_byte(65);
    66  |   encoderCC   =  eeprom_read_byte(66);
    67  |   encoderBut  = eeprom_read_byte(567;
    */

    memoryLoc= note;
    memoryData = key;
    if ((memoryLoc >= 0 ) && (memoryLoc < 68)) {  // valid memory locations
      eeprom_write_byte(memoryLoc, memoryData);
    }  
    NEO_update();
  }
}
