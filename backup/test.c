#include <stdio.h>

void swap(void *a, void *b){
    int temp = *(double*)a;
    *(double*)a=*(double*)b;
    *(double*)b=temp;
}

int main(int argc, char const *argv[])
{
    double a,b,c;
    printf("실수 3개 입력 :");
    scanf("%lf %lf %lf", &a,&b,&c);

    double* p1 = &a;
    double* p2 = &b;
    double* p3 = &c;

    if(a>b) swap(p1,p2);
    if(b>c) swap(p2,p3);
    if(a>b) swap(p1,p2);

    printf("정렬된 값 출력: %lf %lf %lf", a,b,c);

    return 0;
}
