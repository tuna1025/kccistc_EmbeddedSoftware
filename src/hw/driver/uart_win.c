#include "uart_win.h"
#include <windows.h>
#include <conio.h>
#include <stdio.h>

/* 방향키처럼 여러 바이트로 변환되는 입력을 임시 저장할 링 버퍼 크기 */
#define RX_BUF_SIZE 256

/*
 * rx_head는 다음 데이터를 저장할 위치이고,
 * rx_tail은 다음 데이터를 꺼낼 위치이다.
 */
static uint8_t rx_buf[RX_BUF_SIZE];
static uint16_t rx_head = 0;
static uint16_t rx_tail = 0;

/* Windows 표준 입출력 장치 핸들 */
static HANDLE hStdout = INVALID_HANDLE_VALUE;
static HANDLE hStdin = INVALID_HANDLE_VALUE;

/* 링 버퍼에 데이터 1바이트를 추가한다. 버퍼가 가득 차면 입력을 버린다. */
static void rx_push(uint8_t c){
    /* head의 다음 위치가 tail이면 버퍼가 가득 찬 상태 */
    uint16_t next=(rx_head +1)%RX_BUF_SIZE;
    if(next !=rx_tail){
        rx_buf[rx_head]=c;
        rx_head=next;
    }
}

/* 링 버퍼에서 데이터 1바이트를 꺼낸다. 데이터가 없으면 false를 반환한다. */
static bool rx_pop(uint8_t * p_data){
    if(rx_head==rx_tail){
        return false;
    }
    *p_data=rx_buf[rx_tail];
    rx_tail=(rx_tail+1)%RX_BUF_SIZE;
    return true;
}

bool uartInit(void)
{
    /* 현재 프로세스에 연결된 콘솔의 표준 입출력 핸들을 가져온다. */
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    hStdin = GetStdHandle(STD_INPUT_HANDLE);

    /* ANSI 이스케이프 시퀀스를 사용할 수 있도록 콘솔 출력 모드를 설정한다. */
    if(hStdout!=INVALID_HANDLE_VALUE){
        DWORD mode=0;
        GetConsoleMode(hStdout,  &mode);
        mode|=ENABLE_VIRTUAL_TERMINAL_PROCESSING | ENABLE_PROCESSED_OUTPUT;
        SetConsoleMode(hStdout,mode);
    }

    /* 이전에 버퍼에 남아 있던 입력을 제거한다. */
    rx_head = 0;
    rx_tail = 0;

    return true;
}

int uartWrite(uint8_t ch, uint8_t *p_data, uint32_t length)
{
    DWORD written = 0;

    /* 현재 Windows 구현에서는 UART 채널 번호를 사용하지 않는다. */
    (void)ch;

    /* 유효한 콘솔 핸들이 있으면 Windows 콘솔 API로 출력한다. */
    if(hStdout!=INVALID_HANDLE_VALUE)
    {
        WriteConsoleA(hStdout, p_data, (DWORD)length, &written, NULL);
    }
    else{
        /* 콘솔 핸들을 얻지 못한 경우 표준 C 출력 함수로 대체한다. */
        fwrite(p_data,1,length,stdout);
        fflush(stdout);
        written=(DWORD)length;
    }
    
    
    return (int)written;
}

bool uartReadBlock(uint8_t ch, uint8_t *p_data, uint32_t timeout)
{
    /* 현재 구현에서는 채널과 timeout 값을 사용하지 않는다. */
    (void)ch;
    (void)timeout;

    /* 방향키 변환 과정에서 버퍼에 남은 데이터가 있으면 먼저 반환한다. */
    if(rx_pop(p_data)){
        return true;
    }

    /* 키 입력이 들어올 때까지 대기한다. _getch()는 입력 문자를 자동 표시하지 않는다. */
    int c=_getch();

    /* Windows 확장 키는 0x00 또는 0xE0 다음에 실제 키 코드가 들어온다. */
    if(c==0x00 || c==0xE0){
        int key=_getch();

        /* 방향키를 일반 터미널과 같은 ANSI ESC 시퀀스로 변환한다. */
        rx_push('\x1B');
        rx_push('[');
        switch(key){
            case 72: rx_push('A');  break; /* 위 */
            case 80: rx_push('B');  break; /* 아래 */
            case 77: rx_push('C');  break; /* 오른쪽 */
            case 75: rx_push('D');  break; /* 왼쪽 */
            default: break;
        }

        /* 변환된 시퀀스의 첫 번째 바이트부터 반환한다. */
        return rx_pop(p_data);
    }

    /* Enter 키의 CR을 CLI에서 처리하기 쉬운 LF로 변환한다. */
    else if(c=='\r'){
        *p_data = '\n';
        return true;
    }

    /* Ctrl+C는 ASCII ETX(0x03)로 전달한다. */
    else if(c==3){
        *p_data=0x03;
        return true;
    }
    else{
        /* 영문, 숫자, 백스페이스 등의 일반 키는 그대로 전달한다. */
        *p_data=(uint8_t)c;
        return true;
    }

    /* 위 분기에서 모두 반환하므로 정상적으로는 도달하지 않는다. */
    return false;
}
