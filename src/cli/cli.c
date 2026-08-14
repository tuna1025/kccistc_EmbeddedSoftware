#include "cli.h"
#include <windows.h>
#include <stdarg.h>
#include <stdlib.h>
#include "uart_win.h"

/* CLI 출력에 사용할 Windows 콘솔 핸들(현재 직접 사용하지는 않음) */
static HANDLE hStdout = INVALID_HANDLE_VALUE;

/* 현재 입력 중인 한 줄을 저장하는 버퍼 */
static char cli_line_buf[CLI_LINE_BUF_MAX];

/* 입력된 전체 문자열 길이와 문자열 시작 기준 커서 위치 */
static uint16_t cli_line_idx = 0;
static uint16_t cli_cursor = 0;

/* ANSI 방향키 시퀀스를 해석하기 위한 상태와 Ctrl+C 콜백 */
static cli_input_state_t input_state = CLI_STATE_NORMAL;
static cli_callback_t ctrl_c_handler = NULL;

/* 현재 커서 위치에 출력 가능한 문자 1바이트를 삽입한다. */
static void handleChrInsert(uint8_t c){
    /* 문자열 끝의 '\0'을 위해 버퍼 마지막 한 칸은 남겨 둔다. */
    if(cli_line_idx>=CLI_LINE_BUF_MAX-1) return;

    /* 커서가 문자열 중간에 있으면 뒤쪽 문자들을 오른쪽으로 한 칸 이동한다. */
    for(int i = cli_line_idx; i>cli_cursor; i--){
        cli_line_buf[i] = cli_line_buf[i-1];
    }

    /* 커서 위치에 문자를 저장하고 길이와 커서를 한 칸 증가시킨다. */
    cli_line_buf[cli_cursor]=c;
    cli_line_idx++;
    cli_cursor++;

    /* C 문자열의 끝을 표시한다. */
    cli_line_buf[cli_line_idx] = '\0';

    /* _getch()는 자동 에코하지 않으므로 입력 문자를 직접 출력한다. */
    cliPrinrf("%c",c);
}

/* 커서 바로 왼쪽의 문자 한 개를 버퍼와 화면에서 삭제한다. */
static void handleBackspace(void)
{
    /* 문자열 시작에서는 더 이상 왼쪽 문자를 삭제할 수 없다. */
    if (cli_cursor == 0)
        return;

    /* 커서 오른쪽의 문자들을 왼쪽으로 한 칸 이동해 삭제 공간을 채운다. */
    for (int i = cli_cursor; i < cli_line_idx; i++)
    {
        cli_line_buf[i - 1] = cli_line_buf[i];
    }

    /* 문자열 길이와 커서 위치를 한 칸 줄인다. */
    cli_line_idx--;
    cli_cursor--;

    /* 줄어든 문자열의 새 끝에 널 종료 문자를 기록한다. */
    cli_line_buf[cli_line_idx] = '\0';

    /* 왼쪽 이동 -> 공백으로 덮어쓰기 -> 다시 왼쪽 이동 */
    cliPrinrf("\b \b");
}

/* CLI 내부 상태를 초기화하고 시작 메시지와 프롬프트를 출력한다. */
void cliInit(void)
{
    /* 현재 콘솔 출력 핸들을 저장한다. */
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

    /* 빈 입력 줄 상태로 모든 인덱스와 버퍼를 초기화한다. */
    cli_line_idx = 0;
    cli_cursor = 0;
    ctrl_c_handler = NULL;
    cli_line_buf[0] = '\0';

    cliPrinrf("\r\n===========================================\r\n");
    cliPrinrf("   MSVC Windows Console CLI Terminal v0.1\r\n");

    cliPrinrf("CLI> ");
}

/* 키보드 입력 1바이트를 받아 키 종류에 따라 처리한다. */
void cliMain(void)
{
    uint8_t rx_data;

    /* UART 계층에서 변환된 키 입력을 한 바이트 읽는다. */
    if (uartReadBlock(0, &rx_data, 0xFFFFFFFF) == true)
    {
        switch (rx_data)
        {
        /* Ctrl+C를 받으면 현재 프로그램을 종료한다. */
        case 0x03:
            exit(0);
            break;

        /* 백스페이스를 받으면 커서 왼쪽 문자 하나를 삭제한다. */
        case '\b':
            handleBackspace();
            break;

        default:
            /* 화면에 표시할 수 있는 ASCII 문자만 입력 버퍼에 삽입한다. */
            if (32 <= rx_data && rx_data <= 126)
            {
                handleChrInsert(rx_data);
            }
            break;
        }
    }
}

/* printf 형식의 문자열을 만든 뒤 UART 출력 함수로 전달한다. */
void cliPrinrf(const char *fmt, ...)
{
    /* 한 번에 출력할 문자열을 저장하는 임시 버퍼 */
    char buf[256];
    va_list args;
    int len;

    /* 가변 인수를 실제 문자열로 변환한다. */
    va_start(args, fmt);
    len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    /* 변환에 성공했고 출력할 문자가 있는 경우에만 전송한다. */
    if (len > 0)
    {
        size_t write_len = (size_t)len;

        /* vsnprintf 결과가 잘렸다면 버퍼에 실제 저장된 길이만 사용한다. */
        if (write_len >= sizeof(buf))
        {
            write_len = sizeof(buf) - 1U;
        }

        /* 문자열 끝의 '\0'은 제외하고 실제 문자만 출력한다. */
        uartWrite(0, (uint8_t *)buf, (uint32_t)write_len);
    }
}

/* TODO: 명령 문자열과 실행할 콜백을 명령어 목록에 등록 */
void cliAdd(char *cmd_str, void (*cmd_func)(uint_fast8_t argc, char *argv[]))
{
    (void)cmd_str;
    (void)cmd_func;
}

/* TODO: 전달받은 핸들러를 Ctrl+C 입력 시 호출하도록 연결 */
void cliSetCtrlHandler(cli_callback_t handler)
{
    ctrl_c_handler = handler;
}
