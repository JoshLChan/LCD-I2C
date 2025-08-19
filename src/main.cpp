#include <Arduino.h>
#include "NHD_OLED_I2C.h"

NHD_OLED_I2C oled(0x27);

const int paramNumber = 5;
uint8_t params[paramNumber] = {
  B00001111,
  B00001001,
  B00001101,
  B00000001,
  B00001000

};

int i = 0;

void setup()
{
  Serial.begin(9600);
  oled.begin();
  // oled.command(LCD_CLEARDISPLAY);
  // oled.command(LCD_BACKLIGHT);
  // oled.command(LCD_SETDDRAMADDR);
  // delayMicroseconds(2000);
}

void loop()
{
  oled.home();
  oled.print("Count:" + (String)i);

  i++;

  delay(1000);
  // oled.command(OLED_SETCOLUMNADDRESS, params, paramNumber);
  // delay(500);
}
