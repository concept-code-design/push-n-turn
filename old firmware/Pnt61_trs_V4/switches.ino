

void handleSwitch(uint8_t switchIndex) {
  switch (TYPE[switchIndex]) {
    case NOTE:
        midiNoteOn(DATA[switchIndex]);
          NEO_writeColor(switchIndex, 0, 50, 200); 
       midiNoteOff(DATA[switchIndex]);
          NEO_clearPixel(switchIndex); 

      break;
    case CC_TOGGLE:
      toggleState[switchIndex] = !toggleState[switchIndex];
      if (toggleState[switchIndex] == 1) {
        midiCC(DATA[switchIndex], VALon[switchIndex]); 
        NEO_writeColor(switchIndex, 30, 90, 180);
      }  else {
        midiCC(DATA[switchIndex] , VALoff[switchIndex]);
        NEO_clearPixel(switchIndex); 

      } 
      break;
    case CC_MOMENTARY:
        midiCC(DATA[switchIndex], VALon[switchIndex]); 
      NEO_writeColor(switchIndex, 0, 190, 10);
        midiCC(DATA[switchIndex], VALoff[switchIndex]); 
      NEO_clearPixel(switchIndex); 
      break;
    default:
      break;
  }
}


/*
In sequence, set one row to OUTPUT and LOW and the other rows to INPUT.
Check each column.
Any column reading LOW is pressed.
Set that row back to INPUT and move on to the next row.
*/
void setScanningRow(int rowNumber) {
  //Hardcoding the sequence save some RAM and faster :)
  (rowNumber==0)?digitalWrite(scanRowSeq[0], LOW):digitalWrite(scanRowSeq[0], HIGH);
  (rowNumber==1)?digitalWrite(scanRowSeq[1], LOW):digitalWrite(scanRowSeq[1], HIGH);
  (rowNumber==2)?digitalWrite(scanRowSeq[2], LOW):digitalWrite(scanRowSeq[2], HIGH);
}

//Read and return the key press status of a given column
//Notes: keys are low activated. When not press, the keys are pull HIGH
bool readKeyPress(int colNumber){
  int readPin = readColSeq[colNumber];
  return (digitalRead(readPin) == 0);
}


//Read all the switches states and update to the global array
void updateSwitchStatus() {
  uint8_t currentKey = 0;
  for (int i = 0; i < 3; i++) {
    pinMode(scanRowSeq[i], OUTPUT);
    digitalWrite(scanRowSeq[i], LOW);
    //For each of the row, read each of the col switch
    //setScanningRow(i);
    for (int j = 0; j < 2; j++) {
      bool isKeyDown = readKeyPress(j);
      bool prevState = keyPressState[i][j];
      if (isKeyDown != prevState){
              lastDebounceTime[currentKey] = millis();
        //Trigger on change events
        //HandleKeyPressEvents(i,j,prevState,isKeyDown);
       // if ((millis() - lastDebounceTime[currentKey]) > DEBOUNCE_DELAY) {

          if (isKeyDown) {
            handleSwitch(currentKey);
         // }
        }
      }
      keyPressState[i][j] = isKeyDown;
      currentKey++;
    } 
    pinMode(scanRowSeq[i], INPUT);
  }
}


