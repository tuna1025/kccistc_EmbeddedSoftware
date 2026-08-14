#include <stdio.h>
#include <stdint.h>

int main(int argc, char const *argv[])
{
    printf("=== Day 8: Safe Memcpy (memmove) Implementation ===\n\n");

    uint8_t data[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A};
    printf("[Initial] ");
    
    return 0;
}

// 복사할 위치, 복사하려는 원본위치
void memmove(void *dest, void *src, unsigned int n)
{
}
