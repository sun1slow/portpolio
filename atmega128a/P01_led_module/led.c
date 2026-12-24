#include "led.h"

// PORT 레지스터 바로 앞 주소가 DDR 레지스터라서 port - 1 로 방향을 설정함
void led_Init(LED_tbl *led)
{
    *(led->port - 1) |= (1 << led->pinNumber);   // 해당 핀만 출력으로
}

void ledOn(LED_tbl *led)
{
    *(led->port) |= (1 << led->pinNumber);       // 해당 핀만 HIGH
}

void ledOff(LED_tbl *led)
{
    *(led->port) &= ~(1 << led->pinNumber);      // 해당 핀만 LOW
}
