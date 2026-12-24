#ifndef LED_H
#define LED_H

#include <avr/io.h>
#include <util/delay.h>

// LED 하나를 표현하는 구조체
typedef struct
{
    volatile uint8_t *port;     // LED가 연결된 PORT 레지스터의 주소
    uint8_t           pinNumber; // 몇 번 핀인지
} LED_tbl;

void led_Init(LED_tbl *led);
void ledOn(LED_tbl *led);
void ledOff(LED_tbl *led);

#endif
