#include <LPC21XX.H>

#include "delay_header.h"
#include "uart_header.h"
#include "bluetooth_header.h"
#include "lcdheader.h"
#include "Motor.h"

/* -------- PIN DEFINITIONS -------- */

#define GREEN_LED   (1 << 6)
#define RED_LED     (1 << 7)
#define BUZZER      (1 << 17)
#define SENSOR      (1 << 3)

/* -------- GLOBAL VARIABLES -------- */

unsigned char buffer[100];

volatile unsigned int index = 0;
volatile unsigned int status = 0;
volatile unsigned char overflow = 0;

unsigned int soil_status = 0;
unsigned int previous_status = 2;

/* -------- MAIN FUNCTION -------- */

int main(void)
{
    /* CLOCK CONFIGURATION */

    VPBDIV = 0x00;

    /* GPIO CONFIGURATION */

    PINSEL0 = (PINSEL0 & ~0x0FFFFFFF) | 0x05;
    PINSEL1 &= ~(3 << 2);

    IODIR0 |= GREEN_LED | RED_LED |
              BUZZER | MOTOR1 |
              LCD_DATA | RS | EN;

    IODIR0 &= ~SENSOR;

    IOCLR0 = GREEN_LED | RED_LED | BUZZER;

    motor_off();

    /* UART INITIALIZATION */

    uart_init();

    /* UART INTERRUPT CONFIGURATION */

    VICIntEnClr = (1 << 6);
    VICIntSelect &= ~(1 << 6);

    VICVectAddr0 = (unsigned long)isr;
    VICVectCntl0 = (1 << 5) | 6;

    U0IER = 0x01;

    VICIntEnable = (1 << 6);

    /* LCD INITIALIZATION */

    lcd_init();

    lcd_display("BLUETOOTH PLANT",
                "WATERING SYSTEM");

    delay_sec(2);

    /* MAIN LOOP */

    while(1)
    {
        /* READ SOIL SENSOR */

        if((IOPIN0 & SENSOR) == 0)
            soil_status = 1;
        else
            soil_status = 0;

        /* BLUETOOTH STATUS COMMAND */

        if(status == 1)
        {
            status = 0;

            if(soil_status == 1)
                uart_string("SOIL WET, MOTOR OFF\r\n");
            else
                uart_string("SOIL DRY, MOTOR ON\r\n");
        }

        /* CHECK SOIL CONDITION */

        if(soil_status != previous_status)
        {
            previous_status = soil_status;

            if(soil_status == 1)
            {
                /* SOIL WET */

                motor_off();

                IOCLR0 = BUZZER | RED_LED;
                IOSET0 = GREEN_LED;

                lcd_display("SOIL WET,",
                            "MOTOR OFF");

                uart_string("SOIL WET, MOTOR OFF\r\n");
            }
            else
            {
                /* SOIL DRY */

                motor_on();

                IOSET0 = BUZZER | RED_LED;
                IOCLR0 = GREEN_LED;

                lcd_display("SOIL DRY,",
                            "MOTOR ON");

                uart_string("SOIL DRY, MOTOR ON\r\n");
            }
        }

        delay_ms(25);
    }
}
