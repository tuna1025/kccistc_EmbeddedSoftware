#include <stdio.h>

void swap(void *a, void *b){
    printf("a: %c, b: %d", *(char*)a, *(int*)b);
    int temp = *(int*)a;
    *(int*)a=*(int*)b;
    *(int*)b=temp;
}

int main(int argc, char const *argv[])
{
    int a = 10;
    int b = 20;

    printf("교환 전: a=%d, b=%d\n", a, b);

    swap(&a, &b);

    printf("교환 후: a=%d, b=%d\n", a, b);

    printf("a: %c, b: %d", (char)a, (int)b);

    return 0;

}
