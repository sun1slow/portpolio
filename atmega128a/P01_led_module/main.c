#include "led.h"

int main(void)
{
    LED_tbl led;

    led.port = &PORTD;   // LED는 PORTD
    led.pinNumber = 0;   // 0번 핀

    led_Init(&led);

    while (1)
    {
        ledOn(&led);
        _delay_ms(300);
        ledOff(&led);
        _delay_ms(300);
    }
}
