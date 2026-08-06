#include <stdio.h>
#include <stdint.h>

#define BIT_SET(var,pos) ((var) |=(1UL<<(pos)))
#define BIT_CLEAR(var,pos) ((var) &= ~(1UL<<(pos)))
#define BIT_TOGGLE(var,pos) ((var) ^= (1UL<<(pos)))
#define BIT_CHECK(var, pos) (((var) & (1UL << (pos))) >> (pos))

void print_bin(uint32_t data){
    for(int i = 31; i>=0; i--){
        printf("%d", (data >> i) & 1UL);
        if(i%4 == 0) printf(" ");
    }
}

void print_result(uint32_t data)
{
    printf("Result   Hex: 0x%x | Bin: ", data);
    print_bin(data);
    printf("\n\n");
}


int main(int argc, char const *argv[])
{
    uint32_t data=0x12345678; //0x5, 0xA를 비트검사에서 많이들 쓴다

    printf("=== Day 1: Bitwise Macro Test ===\n");
    printf("[Init]   Hex: 0x%x| Bin: ",data);
    print_bin(data);
    printf("\n\n");

    printf("[SET]    Target: Bit 0\n");
    BIT_SET(data, 0);
    print_result(data);

    printf("[CLEAR]  Target: Bit 4\n");
    BIT_CLEAR(data, 4);
    print_result(data);

    printf("[TOGGLE] Target: Bit 3\n");
    BIT_TOGGLE(data, 3);
    print_result(data);


   printf("[CHECK]  Bit 3 is currently: %d\n", BIT_CHECK(data, 3));

    return 0;
}
