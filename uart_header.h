#ifndef UART_HEADER_H
#define UART_HEADER_H

#include <LPC21XX.H>

void uart_init(void);
void uart_tx(unsigned char data);
void uart_string(unsigned char *str);

void uart_init(void)
{
    PINSEL0 = (PINSEL0 & ~0x0F) | 0x05;

    U0LCR = 0x83;

    U0DLL = 98;
    U0DLM = 0;

    U0LCR = 0x03;

    U0FCR = 0x07;
}

void uart_tx(unsigned char data)
{
    while((U0LSR & 0x20) == 0);

    U0THR = data;
}

void uart_string(unsigned char *str)
{
    while(*str != '\0')
        uart_tx(*str++);
}

#endif



