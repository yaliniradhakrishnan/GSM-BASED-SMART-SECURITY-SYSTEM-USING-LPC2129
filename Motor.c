#include <LPC21XX.H>
#include "Motor.h"

void motor_on(void)
{
    IOSET0 = MOTOR1;
}

void motor_off(void)
{
    IOCLR0 = MOTOR1;
}
