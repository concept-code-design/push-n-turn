void check_PROGBOOT_REQUEST(){
    // Go in bootloader mode if connected with encoder button pressed
  if (!digitalRead(PROGBOOT_BTN))
  {                             
  for (int i = 0 ; i < NEO_COUNT; i++ )  NEO_writeColor(i,   33, 13, 0);// NEO_Wheel(i, CRIMSON, 0);
  NEO_update();  
  USB_CTRL = 0;
  EA = 0;
  TMOD = 0;
  __asm lcall #BOOT_LOAD_ADDR __endasm;
  }
}

void init_PINS(){
  pinMode(ROW_1, INPUT);
  pinMode(ROW_2, INPUT);
  pinMode(ROW_3, INPUT);

  digitalWrite(ROW_1, HIGH);
  digitalWrite(ROW_2, HIGH);
  digitalWrite(ROW_3, HIGH);
  
  pinMode(COL_1, INPUT_PULLUP);
  pinMode(COL_2, INPUT_PULLUP);

   // pinMode(PIN_NEO, OUTPUT);
   // digitalWrite(PIN_NEO, LOW);
    pinMode(ENCODER_A, OUTPUT_OD);
    pinMode(ENCODER_B, INPUT_PULLUP);
   // pinMode(ENCODER_BTN, INPUT_PULLUP);
   // int valA = digitalRead(ENCODER_A);
   // int valB = digitalRead(ENCODER_B);
   // encPrevVal_s = (valA << 1) + valB;
    for (int i = 0  ; i < 7; i++){
     NEO_writeColor(i,   36, 139, 159);
     delay(100);
    }
    NEO_clearAll();
}