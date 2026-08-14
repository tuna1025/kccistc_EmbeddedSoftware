#include <stdio.h>
#include <stdint.h>

/*- **Day 4. 비트 단위 Reverse (Mirroring)**
    - **입력:** 8비트 정수 `0b11010010`
    - **출력:** `0b01001011` (비트 순서 반전)
    - **제약조건:** Lookup Table(LUT)을 사용하지 않고 O(1) 비트 연산으로 구현.
*/



uint8_t reverseBits(uint8_t a){
    //a = ((a & 0xF0) >>4) | ((a&0x0F)<<4);

    return (
        (a&0x80) >> 7 |
        (a&0x40) >> 5 |
        (a&0x20) >> 3 |
        (a&0x10) >> 1 |
        (a&0x08) << 1 |
        (a&0x04) << 3 |
        (a&0x02) << 5 |
        (a&0x01) << 7
    );
}

void printBits(uint8_t x)
{
    for (int i = 7; i >= 0; i--)
    {
        printf("%d", (x >> i) & 1);

        if (i == 4)
            printf(" ");
    }
}

int main(int argc, char const *argv[])
{
    printf("=== Day 4: Bitwise Reverse (Mirroring) ===\n\n");

    uint8_t data[] = {0xD2, 0x0F, 0xAA, 0x12};
    uint8_t ans[] = {0x4B, 0xF0, 0x55, 0x48};

    for (int i = 0; i < 4; i++)
    {

        printf("Case %d:\n", i + 1);

        printf("    Input : 0x%02X (", data[i]);
        printBits(data[i]);
        printf(")\n");

        uint8_t output = reverseBits(data[i]);

        printf("    Output: 0x%02X (", output);
        printBits(output);
        printf(")\n");

        if(output == ans[i]) printf("    Verify: OK\n");
        else printf("    Verify: False\n");

        printf("-----------------------------------------------\n");
    }
    return 0;
}
