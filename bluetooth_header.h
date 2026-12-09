#ifndef BLUETOOTH_HEADER_H
#define BLUETOOTH_HEADER_H

#include <LPC21XX.H>

extern unsigned char buffer[100];

extern volatile unsigned int index;
extern volatile unsigned int status;
extern volatile unsigned char overflow;

unsigned int check_status(unsigned char *str);

unsigned int check_status(unsigned char *str)
{
    unsigned char command[] = "STATUS";
    unsigned int j;

    for(j = 0; command[j] != '\0'; j++)
    {
        if(str[j] != command[j])
            return 0;
    }

    return (str[j] == '\0');
}

void isr(void) __irq
{
    unsigned char iir;
    unsigned char data;

    while(1)
    {
        iir = U0IIR;

        if(iir & 0x01)
            break;

        if(((iir & 0x0E) == 0x04) ||
           ((iir & 0x0E) == 0x0C))
        {
            while(U0LSR & 0x01)
            {
                data = U0RBR;

                if(data == '\r' || data == '\n')
                {
                    if(index > 0)
                    {
                        if(!overflow)
                        {
                            buffer[index] = '\0';

                            if(check_status(buffer))
                                status = 1;
                        }

                        index = 0;
                        overflow = 0;
                    }
                }
                else if(!overflow)
                {
                    if(index < 99)
                        buffer[index++] = data;
                    else
                        overflow = 1;
                }
            }
        }
        else
            break;
    }

    VICVectAddr = 0;
}

#endif
