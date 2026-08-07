#include <stdio.h>
#define MAX 1000001


int prime[MAX];

#include <stdio.h>
#include <time.h>

int main(void)
{
    int count;
    int pn_count = 0;
    clock_t start_time, end_time;

    printf("Input Number: ");
    scanf("%d", &count);

    start_time = clock();

    prime[0] = 1;
    prime[1] = 1;


    for (int i = 2; i <= count / i; i++) // 루트 cnt 까지만 반복
    {
        if (prime[i] == 0) // 현재 수인 i가 아직 합성수로 표시되지않았으면
        {
            for (int j = i * i; j < count; j += i) // i의 배수를 합성수로 표시
            {
                prime[j] = 1;
            }
        }
    }


    for (int i = 2; i < count; i++)
    {
        if (prime[i] == 0)
        {
            printf("%5d", i);
            pn_count++;

            if (pn_count % 5 == 0)
            {
                printf("\r\n");
            }
        }
    }

    end_time = clock();

    printf("\r\nfind count: %d", pn_count);
    printf("\r\nrun time : %.6f s",
           (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}
