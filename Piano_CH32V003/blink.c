#include "ch32fun.h"

#define BLINK_PIN PC4

int main(void)
{
    SystemInit();
    funGpioInitAll();
    funPinMode(BLINK_PIN, GPIO_Speed_10MHz | GPIO_CNF_OUT_PP);

    for (;;)
    {
        funDigitalWrite(BLINK_PIN, FUN_HIGH);
        Delay_Ms(250);
        funDigitalWrite(BLINK_PIN, FUN_LOW);
        Delay_Ms(250);
    }
}
