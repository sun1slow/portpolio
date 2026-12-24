#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

#define FND_DATA_DDR    DDRB
#define FND_DATA_PORT   PORTB
#define FND_SELECT_DDR  DDRC
#define FND_SELECT_PORT PORTC

void FND_Display(uint16_t data);

int main(void)
{
    FND_DATA_DDR = 0xFF;
    FND_SELECT_DDR = 0xFF;
    FND_SELECT_PORT = 0x00; // 모든 자리 끔
    FND_DATA_PORT = 0xFF;   // 모든 세그먼트 끔

    uint16_t count = 0;
    uint32_t timeTick = 0;
    uint32_t prevTime = 0;

    while (1)
    {
        FND_Display(count);

        // 100ms가 지나면 숫자를 1 올림
        if (timeTick - prevTime > 100)
        {
            prevTime = timeTick;
            count++;
            if (count > 9999) count = 0;
        }

        _delay_ms(1);
        timeTick++;
    }
}

// 호출될 때마다 한 자리씩 돌아가며 켬 (다이내믹 구동)
void FND_Display(uint16_t data)
{
    static uint8_t position = 0;  // 함수가 끝나도 값이 유지됨
    uint8_t fndData[10] =
    {
        0x3f, 0x06, 0x5b, 0x4f, 0x66,
        0x6d, 0x7d, 0x27, 0x7f, 0x67
    };

    switch (position)
    {
        case 0: // 천의 자리
            FND_SELECT_PORT |= (1 << 0);
            FND_SELECT_PORT &= ~((1 << 1) | (1 << 2) | (1 << 3));
            FND_DATA_PORT = (uint8_t)~fndData[data / 1000];
            break;

        case 1: // 백의 자리
            FND_SELECT_PORT |= (1 << 1);
            FND_SELECT_PORT &= ~((1 << 0) | (1 << 2) | (1 << 3));
            FND_DATA_PORT = (uint8_t)~fndData[data / 100 % 10];
            break;

        case 2: // 십의 자리
            FND_SELECT_PORT |= (1 << 2);
            FND_SELECT_PORT &= ~((1 << 0) | (1 << 1) | (1 << 3));
            FND_DATA_PORT = (uint8_t)~fndData[data / 10 % 10];
            break;

        case 3: // 일의 자리
            FND_SELECT_PORT |= (1 << 3);
            FND_SELECT_PORT &= ~((1 << 0) | (1 << 1) | (1 << 2));
            FND_DATA_PORT = (uint8_t)~fndData[data % 10];
            break;
    }

    position++;
    position = position % 4;  // 0~3 반복
}
