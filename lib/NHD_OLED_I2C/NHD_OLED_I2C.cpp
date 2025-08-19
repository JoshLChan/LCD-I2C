#include "NHD_OLED_I2C.h"
#include <inttypes.h>

NHD_OLED_I2C::NHD_OLED_I2C(int address)
{
    _address = address;
}

void NHD_OLED_I2C::begin()
{
    Wire.begin();

    delay(50);

    extenderSend(LCD_NOBACKLIGHT); // reset expanderand turn backlight off (Bit 8 =1)
    delay(1000);

    write4bits(0x03 << 4);
    delayMicroseconds(4500);
    write4bits(0x03 << 4);
    delayMicroseconds(4500);
    write4bits(0x03 << 4);
    delayMicroseconds(150);
    write4bits(0x02 << 4);

    uint8_t _displayfunction = LCD_4BITMODE | LCD_2LINE | LCD_5x8DOTS;
    uint8_t _displaycontrol = LCD_DISPLAYON | LCD_CURSOROFF | LCD_BLINKOFF;

    command(LCD_FUNCTIONSET | _displayfunction);
    command(LCD_DISPLAYCONTROL | _displaycontrol);
    
    clear();
    uint8_t _displaymode = LCD_ENTRYLEFT | LCD_ENTRYSHIFTDECREMENT;
    command(LCD_ENTRYMODESET | _displaymode);

    
}

void NHD_OLED_I2C::extenderSend(uint8_t val)
{
    Wire.beginTransmission(_address);
    Wire.write((int)val | LCD_BACKLIGHT);
    Wire.endTransmission();
}

void NHD_OLED_I2C::clear()
{
    command(LCD_CLEARDISPLAY);
    delayMicroseconds(2000);
}
void NHD_OLED_I2C::home()
{
    command(LCD_RETURNHOME);
    delayMicroseconds(2000);
}

inline size_t NHD_OLED_I2C::write(uint8_t value)
{
    send(value, Rs);
    return 1;
}

inline void NHD_OLED_I2C::command(uint8_t command)
{
    send(command, 0);
}

void NHD_OLED_I2C::send(uint8_t command, uint8_t mode)
{
    uint8_t highnib = command & 0xf0;
    uint8_t lownib = (command << 4) & 0xf0;
    write4bits(highnib | mode);
    write4bits(lownib | mode);
}

void NHD_OLED_I2C::write4bits(uint8_t command)
{
    extenderSend(command);
    pulseEnable(command);
}

void NHD_OLED_I2C::pulseEnable(uint8_t data)
{
    extenderSend(data | En);
    delayMicroseconds(1);

    extenderSend(data | ~En);
    delayMicroseconds(50);
}
