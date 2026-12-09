#ifndef LCD_HEADER_H
#define LCD_HEADER_H

#include <LPC21XX.H>
#include "delay_header.h"

#define LCD_DATA    (0x0F << 10)
#define RS          (1 << 8)
#define EN          (1 << 9)

void lcd_enable(void);
void lcd_nibble(unsigned char data);
void lcd_command(unsigned char cmd);
void lcd_data(unsigned char data);
void lcd_init(void);
void lcd_display(unsigned char *line1,
                 unsigned char *line2);

void lcd_enable(void)
{
    IOSET0 = EN;
    delay_ms(1);
    IOCLR0 = EN;
}

void lcd_nibble(unsigned char data)
{
    IOCLR0 = LCD_DATA;
    IOSET0 = (data & 0x0F) << 10;
    lcd_enable();
}

void lcd_command(unsigned char cmd)
{
    IOCLR0 = RS;

    lcd_nibble(cmd >> 4);
    lcd_nibble(cmd & 0x0F);

    delay_ms(2);
}

void lcd_data(unsigned char data)
{
    IOSET0 = RS;

    lcd_nibble(data >> 4);
    lcd_nibble(data & 0x0F);

    delay_ms(2);
}

void lcd_init(void)
{
    IODIR0 |= LCD_DATA | RS | EN;

    delay_ms(20);

    IOCLR0 = RS;

    lcd_nibble(0x03);
    delay_ms(5);

    lcd_nibble(0x03);
    delay_ms(1);

    lcd_nibble(0x03);
    delay_ms(1);

    lcd_nibble(0x02);
    delay_ms(1);

    lcd_command(0x28);
    lcd_command(0x0C);
    lcd_command(0x06);
    lcd_command(0x01);

    delay_ms(5);
}

void lcd_display(unsigned char *line1,
                 unsigned char *line2)
{
    unsigned int j;

    lcd_command(0x01);
    lcd_command(0x80);

    for(j = 0; line1[j] != '\0' && j < 16; j++)
        lcd_data(line1[j]);

    lcd_command(0xC0);

    for(j = 0; line2[j] != '\0' && j < 16; j++)
        lcd_data(line2[j]);
}

#endif
