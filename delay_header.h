#ifndef DELAY_HEADER_H
#define DELAY_HEADER_H

#include <LPC21XX.H>

void delay_ms(unsigned int ms)
{
    T0TCR = 0x02;
    T0PR = 15000 - 1;
    T0PC = 0;
    T0TC = 0;

    T0TCR = 0x01;

    while(T0TC < ms);

    T0TCR = 0x00;
}

void delay_sec(unsigned int sec)
{
    T0TCR = 0x02;
    T0PR = 15000000 - 1;
    T0PC = 0;
    T0TC = 0;

    T0TCR = 0x01;

    while(T0TC < sec);

    T0TCR = 0x00;
}

#endif

   
