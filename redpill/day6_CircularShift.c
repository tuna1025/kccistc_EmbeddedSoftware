#include <stdio.h>
#include <stdint.h>
/*
- **Day 6. 원형 비트 시프트 (Circular Shift/Rotate)**
    - **입력:** 32비트 정수, 이동할 비트 수 `n`, 방향(Left/Right)
    - **출력:** 회전된 결과값
    - **제약조건:** 버려지는 비트가 반대편으로 채워져야 함.
    - **실행결과:**
    === Day 6: Circular Shift (Rotate) ===

    [Init]   Hex: 0xF0000000
             Bin: 1111 0000 0000 0000 0000 0000 0000 0000

    [ROL 4]  Hex: 0x0000000F
             Bin: 0000 0000 0000 0000 0000 0000 0000 1111
             (MSB bits moved to LSB)

    [ROR 4]  Hex: 0xF0000000
             Bin: 1111 0000 0000 0000 0000 0000 0000 0000
             (Restored to original)

    [Test 2] Data: 0x12345678 -> ROR 8 -> 0x78123456

*/

void printBits(uint32_t x);
uint32_t rol(uint32_t x, int n);
uint32_t ror(uint32_t x, int n);

int main(int argc, char const *argv[])
{
    uint32_t data = 0xF0000000;

    printf("=== Day 6: Circular Shift (Rotate) ===\n");

    printf("[Init]   Hex: 0x%08X\n", data);
    printf("         Bin: ");
    printBits(data);
    printf("\n\n");

    data = rol(data, 4);

    printf("[ROL 4]  Hex: 0x%08X\n", data);
    printf("         Bin: ");
    printBits(data);
    printf("\n");
    printf("         (MSB bits moved to LSB)\n\n");

    data = ror(data, 4);

    printf("[ROR 4]  Hex: 0x%08X\n", data);
    printf("         Bin: ");
    printBits(data);
    printf("\n");
    printf("         (Restored to original)\n\n");

    uint32_t test = 0x12345678;
    uint32_t result = ror(test, 8);

    printf("[Test 2] Data: 0x%08X -> ROR 8 -> 0x%08X\n",
           test, result);
    return 0;
}

uint32_t rol(uint32_t x, int n)
{
    n %= 32; // 최대 비트 수 초과 방지

    // 0110 1100  => 8비트를 예시로 왼쪽으로 3밀어내면
    // 0110 0000 | 0000 0011 오른쪽으로 8-3 만큼 밀어낸 것과 or연산
    // 0110 0011

    x = (x << n) | (x >> 32 - n); // 밀어낸 부분과 반대편으로 밀린 부분을 or 연산
    return x;
}

// 같은 원리 다른 방향
uint32_t ror(uint32_t x, int n)
{
    n %= 32;

    x = (x >> n) | (x << 32 - n);
    return x;
}

void printBits(uint32_t x)
{
    for (int i = 31; i >= 0; i--)
    {
        printf("%d", (x >> i) & 1);

        if (i % 4 == 0)
            printf(" ");
    }
}
