void readEEPROM(){
  for (int i = 0; i < NUM_SWITCHES; i++) {
    TYPE[i] = eeprom_read_byte(0+i);
    DATA[i] = eeprom_read_byte(16+i);
    VALon[i]  = eeprom_read_byte(32+i);
    VALoff[i] = eeprom_read_byte(48+i);
  }

  MIDI_CHANNEL = eeprom_read_byte(64);
  encStepSize =  eeprom_read_byte(65);
  encoderCC   =  eeprom_read_byte(66);
  encoderBut  = eeprom_read_byte(67);
  encoderCHANNEL = eeprom_read_byte(68);
}

void writeEEPROM(){
    for (int i = 0; i < NUM_SWITCHES; i++) {
    eeprom_write_byte(0+i, TYPE[i]);
    eeprom_write_byte(16+i, DATA[i]);
    eeprom_write_byte(32+i, VALon[i]);
    eeprom_write_byte(48+i, VALoff[i]);
  }

  eeprom_write_byte(64, MIDI_CHANNEL);
  eeprom_write_byte(65, encStepSize);
  eeprom_write_byte(66, encoderCC);
  eeprom_write_byte(67, encoderBut);
  eeprom_write_byte(68, encoderCHANNEL);
}