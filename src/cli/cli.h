#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

/* 한 줄에 입력할 수 있는 전체 버퍼 크기(마지막 '\0' 포함) */
#define CLI_LINE_BUF_MAX 128

/* 등록 가능한 명령어, 명령 인수, 명령 기록의 최대 개수 */
#define CLI_CMD_LIST_MAX 32
#define CLI_CMD_ARG_MAX 16
#define CLI_HIST_MAX 10

/* 인수가 없는 간단한 CLI 이벤트 콜백 형식 */
typedef void (*cli_callback_t)(void);

/* 여러 바이트로 구성되는 ANSI 키 입력을 해석하기 위한 상태 */
typedef enum{
    CLI_STATE_NORMAL = 0,      /* 일반 키 입력 대기 */
    CLI_STATE_ESC_RCVD,        /* ESC(0x1B)를 받은 상태 */
    CLI_STATE_BRACKET_RCVD,    /* ESC 다음 '['를 받은 상태 */
}cli_input_state_t;

/* CLI 초기화 및 입력 처리 */
void cliInit(void);
void cliMain(void);

/* printf와 같은 형식으로 CLI 출력 */
void cliPrinrf(const char *fmt, ...);

/* 명령어 및 Ctrl+C 처리 콜백 등록 인터페이스 */
void cliAdd(char * cmd_str, void (*cmd_func)(uint_fast8_t argc, char *argv[]));
void cliSetCtrlHandler(cli_callback_t handler);
