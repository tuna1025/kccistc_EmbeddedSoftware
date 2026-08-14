#include <stdio.h>
#include "app.h"

/* 프로그램 실행이 시작되는 진입점 */
int main(int argc, char const *argv[])
{
    /* 현재는 명령행 인수를 사용하지 않음 */
    (void)argc;
    (void)argv;

    /* UART와 CLI 등 애플리케이션 구성 요소 초기화 */
    appInit();

    /* 애플리케이션의 메인 반복문 실행 */
    appMiain();

    return 0;
}
