#include <stdio.h>

int main(void)
{

    int a, b;
    char op;
    printf("int : ");
    scanf("%d %c %d", &a, &op, &b);
    switch (op)
    {
    case '*':
        printf("%d %c %d = %d", a, op, b, a * b);
        break;
    case '+':
        printf("%d %c %d = %d", a, op, b, a + b);
        break;
    case '-':
        printf("%d %c %d = %d", a, op, b, a - b);
        break;
    case '/':
        if (b == 0)
        {
            printf("no zero denominator");
            break;
        }
        printf("%d %c %d = %d", a, op, b, a / b);
        break;
    default:
        printf("Enter only op");
    }

    return 0;
}
