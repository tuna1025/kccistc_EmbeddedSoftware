#include "app.h"
#include "cli.h"
#include "uart_win.h"

/* 하드웨어 추상 계층을 먼저 초기화한 뒤 상위 CLI를 초기화한다. */
void appInit(void)
{
    uartInit();
    cliInit();
}

/* 프로그램이 실행되는 동안 CLI 입력을 계속 처리한다. */
void appMiain(void)
{
    while (1)
    {
        /* 한 번 호출할 때 키 입력 한 바이트를 처리한다. */
        cliMain();
    }
}
