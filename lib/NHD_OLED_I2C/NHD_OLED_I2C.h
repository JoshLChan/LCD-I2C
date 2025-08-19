#ifndef NHD_OLEDI2C_h
#define NHD_OLEDI2C_h

#include <inttypes.h>
#include <Arduino.h>
#include "Wire.h"
#include "Print.h"

#define OLED_SETCOLUMNADDRESS 0x15
#define OLED_SETROWADDRESS 0x75
#define OLED_WRITERAMCOMMAND 0x5C
#define OLED_READRAMCOMMAND 0x5D
#define OLED_DISPLAYRAMTOPANEL 0xA0
#define OLED_SETDISPLAYSTARTLINE 0xA1
#define OLED_SETDISPLAYOFFSET 0xA2
#define OLED_SETDISPLAYMODE_ALLOFF 0xA4
#define OLED_SETDISPLAYMODE_ALLON 0xA5
#define OLED_SETDISPLAYMODE_RESET 0xA6
#define OLED_SETDISPLAYMODE_INVERSE 0xA7
#define OLED_SETSLEEP_ON 0xAE
#define OLED_SETSLEEP_OFF 0xAF
#define OLED_OSCILLATORFREQUENCY 0xB3
#define OLED_SETPRECHARGE 0xB1
#define OLED_SETSECONDPRECHARGE 0xB6
#define OLED_MASTERLOOKUPTABLE_GRAYSCALE 0xB8
#define OLED_NOOPERATION 0xE3

// commands
#define LCD_CLEARDISPLAY 0x01
#define LCD_RETURNHOME 0x02
#define LCD_ENTRYMODESET 0x04
#define LCD_DISPLAYCONTROL 0x08
#define LCD_CURSORSHIFT 0x10
#define LCD_FUNCTIONSET 0x20
#define LCD_SETCGRAMADDR 0x40
#define LCD_SETDDRAMADDR 0x80

// flags for display entry mode
#define LCD_ENTRYRIGHT 0x00
#define LCD_ENTRYLEFT 0x02
#define LCD_ENTRYSHIFTINCREMENT 0x01
#define LCD_ENTRYSHIFTDECREMENT 0x00

// flags for display on/off control
#define LCD_DISPLAYON 0x04
#define LCD_DISPLAYOFF 0x00
#define LCD_CURSORON 0x02
#define LCD_CURSOROFF 0x00
#define LCD_BLINKON 0x01
#define LCD_BLINKOFF 0x00

// flags for display/cursor shift
#define LCD_DISPLAYMOVE 0x08
#define LCD_CURSORMOVE 0x00
#define LCD_MOVERIGHT 0x04
#define LCD_MOVELEFT 0x00

// flags for function set
#define LCD_8BITMODE 0x10
#define LCD_4BITMODE B00100000
#define LCD_2LINE 0x08
#define LCD_1LINE 0x00
#define LCD_5x10DOTS 0x04
#define LCD_5x8DOTS 0x00

// flags for backlight control
#define LCD_BACKLIGHT 0x08
#define LCD_NOBACKLIGHT 0x00

#define En B00000100 // Enable bit
#define Rw B00000010 // Read/Write bit
#define Rs B00000001 // Register select bit

class NHD_OLED_I2C : public Print
{
public:
    NHD_OLED_I2C(int address);
    int _address = 0x27;
    void begin();
    // void print(int val);
    virtual size_t write(uint8_t value);

    void clear();
    void home();

private:
    void extenderSend(uint8_t val);
    void send(uint8_t command, uint8_t mode);
    void command(uint8_t command);
    void write4bits(uint8_t val);
    void pulseEnable(uint8_t data);
};

#endif NHD_OLEDI2C_h