#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

int main(void)
{
    DDRG = 0x00;    // G 포트(버튼)를 입력으로
    DDRD = 0xFF;    // D 포트(LED)를 출력으로

    uint8_t ledData = 0x01;
    uint8_t buttonData;

    PORTD = 0x00;   // LED 꺼진 상태로 시작

    while (1)
    {
        buttonData = PING;  // 버튼 상태 읽기 (풀업이라 누르면 0)

        // PG0 버튼: 왼쪽으로 한 칸씩 이동
        if ((buttonData & (1 << 0)) == 0)
        {
            PORTD = ledData;
            ledData = (ledData >> 7) | (ledData << 1);
            _delay_ms(300);
        }

        // PG1 버튼: 오른쪽으로 한 칸씩 이동
        if ((buttonData & (1 << 1)) == 0)
        {
            PORTD = ledData;
            ledData = (ledData >> 1) | (ledData << 7);
            _delay_ms(300);
        }
    }
}
