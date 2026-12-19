void init_NEO(){
     pinMode(PIN_NEO, OUTPUT_OD);   // switch to NEO output
   digitalWrite(PIN_NEO, LOW);
    NEO_clearAll();
      for (int i = 0; i < NEO_COUNT; i++) set_pixel_for_RGB_LED(ledData, i, 120,80,50);
    NEO_clearAll();

}


void NEO_clearAll(){
  for (int i = 0; i < NEO_COUNT; i++) set_pixel_for_RGB_LED(ledData, i, 0,0,0);
  NEO_update(); 
}

void NEO_clearPixel(uint8_t pixel){
  NEO_writeColor(pixel, 0,0,0);
  NEO_update();
}

void NEO_writeColor(uint8_t pixel, uint8_t r, uint8_t g, uint8_t b){
    set_pixel_for_RGB_LED(ledData, pixel, r,g,b);
    NEO_update();
}

void NEO_update(){
  // pinMode(PIN_NEO, OUTPUT);   // switch to NEO output
   digitalWrite(PIN_NEO, LOW);
  neopixel_show_P3_4(ledData, LEDBUF);
    digitalWrite(ENCODER_A, 1);

  //pinMode(ENCODER_A, INPUT_PULLUP);
  //uint8_t valA = digitalRead(ENCODER_A);
}

// // Input a value 0 to 255 to get a color value.
// // The colours are a transition r - g - b - back to r.
void NEO_Wheel(int pixel, int WheelPos, bool update) {
  //hues[pixel] = WheelPos;
  WheelPos = 255 - WheelPos;
  if(WheelPos < 85) {
    r = 255 - WheelPos * 3;
    g = 0;
    b = WheelPos * 3;
    //NEO_writeColor(pixel, 255 - WheelPos * 3, 0, WheelPos * 3);
  }
  if(WheelPos < 170) {
    WheelPos -= 85;
    r = 0;
    g = WheelPos * 3;
    b = 255 - WheelPos * 3;
    //NEO_writeColor(pixel, 0, WheelPos * 3, 255 - WheelPos * 3);
  } else {
  WheelPos -= 170;
  r = WheelPos * 3;
  g = 255 - WheelPos * 3;
  b = 0;
  }
  //NEO_writeColor(pixel, WheelPos * 3, 255 - WheelPos * 3, 0);  
  NEO_writeColor(pixel, r, g, b);
   if (update) NEO_update();
}