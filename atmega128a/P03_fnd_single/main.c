#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

int main(void)
{
    // 0~9 숫자 모양 코드 (지역 변수)
    uint8_t FND_Number[] = {
        0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x27, 0x7F, 0x67
    };

    int count = 0;

    DDRA = 0xFF;    // A 포트(세그먼트)를 출력으로

    while (1)
    {
        PORTA = FND_Number[count];
        count = (count + 1) % 10;   // 0~9 반복
        _delay_ms(500);
    }
}
