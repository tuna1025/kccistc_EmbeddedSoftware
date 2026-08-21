#include <stdio.h>

/*
- **Day 11. 함수 포인터 배열을 이용한 계산기**
    - **입력:** 연산자 ID (0:Add, 1:Sub, 2:Mul...), 두 정수
    - **출력:** 연산 결과
    - **제약조건:** `if`나 `switch` 문 사용 금지. enum사용
    - **실행결과:**
    === Day 11: Function Pointer Array Calculator ===

    Select (0:Add, 1:Sub, 2:Mul, 3:Div, 4:Exit): 0
    Input two integers: 1 2
    >> Result: 3

    Select (0:Add, 1:Sub, 2:Mul, 3:Div, 4:Exit): 1
    Input two integers: 2 1
    >> Result: 1

    Select (0:Add, 1:Sub, 2:Mul, 3:Div, 4:Exit): 2
    Input two integers: 2 1
    >> Result: 2

    Select (0:Add, 1:Sub, 2:Mul, 3:Div, 4:Exit): 3
    Input two integers: 1 2
    >> Result: 0

    Select (0:Add, 1:Sub, 2:Mul, 3:Div, 4:Exit): 4
*/

typedef enum
{
    ADD,
    SUB,
    MUL,
    DIV,
    EXIT
} opt;

typedef int (*opt_func)(int, int);

int add(int a, int b);
int sub(int a, int b);
int mul(int a, int b);
int div(int a, int b);

int main(int argc, char const *argv[])
{
    opt_func operations[] = {
        [ADD] = add,
        [SUB] = sub,
        [MUL] = mul,
        [DIV] = div
    }; // 근데 어차피 0,1,2,3 인덱스 고정인데 enum쓸필요가 있나 싶긴하네
    

    int num;
    int a, b;
    int res;

    printf("=== Day 11: Function Pointer Array Calculator ===\n\n");

    while (1)
    {
        printf("Select (0:Add, 1:Sub, 2:Mul, 3:Div, 4:Exit):");
        scanf("%d", &num);

        if (num == 4)
            exit(0); // void 함수 포인터로 만들어서 exit까지 넣을까 흠.. 배보다 배꼽이 커지는데

        printf("Input two integers:");
        scanf("%d %d", &a, &b);

        res = operations[num](a,b);

        printf(">> Result: %d \n\n", res);
    }

    return 0;
}

int add(int a, int b)
{
    return a + b;
}

int sub(int a, int b)
{
    return a - b;
}

int mul(int a, int b)
{
    return a * b;
}

int div(int a, int b)
{
    if (b == 0)
    {
        printf("Error! 0으로 나눌 수 없습니다.\n");
        return 0;
    }
    return a / b;
}

