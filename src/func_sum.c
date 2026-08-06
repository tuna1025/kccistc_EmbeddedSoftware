#include <stdio.h>

long long sum(int n){
    long long result=0;
    result = 1 + n;
    long long half = n / 2;
    result = result * half;
    return result;
}
int input;

int main(int argc, char const *argv[])
{
    long long input=1000000000000;
    //scanf("%d", &input);
    long long  result=sum(input);
    printf("%I64d",result);
    return 0;
}