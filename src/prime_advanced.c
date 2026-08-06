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

    for (int i = 2; i < count; i++)
    {
        int pn = 1;

        for (int j = 2; j * j <= i; j++)
        {
            if (i % j == 0)
            {
                pn = 0;
                break;
            }
        }

        if (pn)
        {
            printf("%5d", i);
            pn_count++;

            if (pn_count % 5 == 0)
                printf("\n");
        }
    }

    end_time = clock();

    printf("\nfind count: %d\n", pn_count);
    printf("time took: %.6f seconds\n",
           (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}