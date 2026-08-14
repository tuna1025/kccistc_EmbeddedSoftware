#include <stdio.h>
#include <stdint.h>
#include <intrin.h>
/*
입력: 32비트 정수
출력: 켜져 있는 비트(1)의 개수
제약조건: 루프(for/while) 없이 비트 연산만으로 구현 (Brian Kernighan 알고리즘 등 활용).
실행결과:
*/
int naive(uint32_t data);
int bk(uint32_t data);
int swar(uint32_t data);
int builtIn(uint32_t data);

int main(int argc, char const *argv[])
{
    uint32_t data[] = {0x00000000, 0x00000007, 0x12345678, 0xFFFFFFFF};

    for (size_t i = 0; i < 4; i++)
    {
        uint32_t input = data[i];
        printf("Case %zu: Input 0x%08X\n", i + 1, input);
        printf("  [Naive]     : %u\n", naive(input));
        printf("  [Kernighan] : %u (Recommended Logic)\n", bk(input));
        printf("  [SWAR]      : %u (Strict Loop-free)\n", swar(input));
        printf("  [Built-in]  : %u\n", builtIn(input));
        printf("------------------------------\n");
    }

    return 0;
}

// 최선 최악 평균 모두 항상 32번 반복
int naive(uint32_t data)
{
    int cnt = 0;

    // 한 칸씩 밀어서 1와 and연산하여 1이면 cnt 증가
    for (int i = 0; i < 32; i++)
    {
        if (data & 1)
            cnt++;
        data >>= 1;
    }
    return cnt;
}

// 1 개수 만큼 반복
int bk(uint32_t data)
{
    int cnt = 0;

    // data가 0이 될 떄까지 반복
    while (data)
    {
        data &= (data - 1); // 핵심 로직
        /*
        8비트를 예시로 1011 0000 일 때 -1 을 하면
        1010 1111 이 되고 원본 1011 0000과 AND 연산을 하면

        1011 0000
        1010 1111
        ---------
        1010 0000 이 된다. 1이 한개 삭제됨
        */
        cnt++;
    }
    return cnt;
}

// 1011 1101 >> 1 == 0101 1110

// 0101 1110 AND
// 0101 0101
// ----------
// 0101 0100

// 1011 1101 - 0101 0100 = 0110 1001
// 01 10 10 01 => 1개 2개 2개 1개 십진수 변환시 원본을 2비트씩 본경우 개수가 일치하는것을 알 수 있다
// 4비트 8비트 16비트 32비트도 식은 다르지만 같은 원리
int swar(uint32_t data)
{
    data = data - ((data >> 1) & 0x55555555);                // 2비트
    data = (data & 0x33333333) + ((data >> 2) & 0x33333333); // 4비트
    data = (data + (data >> 4)) & 0x0F0F0F0F;                // 8비트
    data = data + (data >> 8);                               // 16비트
    data = data + (data >> 16);                              // 32비트

    return data & 0x3F; // 답은 32 안쪽이니 0011 1111 AND 연산해서 하위 6비트만 남기기
}

int builtIn(uint32_t data)
{
    return __popcnt(data);
}