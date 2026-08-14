#include <stdio.h>
#include <stdint.h>
/*RGB565는 하나의 픽셀 색상 정보를 16비트에 저장하는 방식으로, Red 5비트, Green 6비트, Blue 5비트로 구성된다.
 일반적인 RGB888은 픽셀당 24비트를 사용하지만 RGB565는 16비트만 사용하므로
 메모리 사용량과 데이터 전송량을 줄일 수 있어 LCD나 MCU 같은 임베디드 환경에서 많이 사용된다.
 하나의 16비트 값 안에 R, G, B 값이 함께 저장되어 있기 때문에 비트 마스킹과 쉬프트
 연산을 이용해 각 색상 값을 분리하고, 필요하면 8비트 크기로 확장해서 사용한다.
*/
// RGB 서브넷 마스크들
#define MASK_RED 0xF800   // 1111 1000 0000 0000
#define MASK_GREEN 0x07E0 // 0000 0111 11110 0000
#define MASK_BLUE 0x001F  // 0000 0000 0001 1111

// 16bit를 RGB영역 별로 쪼갬
void parse_rgb565(uint16_t color)
{
    uint8_t r = (color & MASK_RED) >> 11;  // 5비트
    uint8_t g = (color & MASK_GREEN) >> 5; // 6비트
    uint8_t b = (color & MASK_BLUE);       // 5비트

    // 8비트로 만들어주기
    uint8_t r8 = r << 3;
    uint8_t g8 = g << 2;
    uint8_t b8 = b << 3;

    printf("Input: 0x%04X\n", color);

    printf("[Raw Value] R: %2d (0x%02X), G: %2d (0x%02X), B: %2d (0x%02X)\n", r, r, g, g, b, b);

    printf("[8-bit Ext] R: %3d,      G: %3d,      B: %3d\n", r8, g8, b8);

    printf("--------------------------------------------------------\n");
}

int main(int argc, char const *argv[])
{
    uint16_t data[] = {0xFFFF, 0xF800, 0x07E0, 0x1234};

    printf("=== Day 3: Packed Data Parsing (RGB565) ===");

    for (int i = 0; i < 4; i++)
    {
        parse_rgb565(data[i]);
    }

    return 0;
}
