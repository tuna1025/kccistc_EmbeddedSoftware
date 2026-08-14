#pragma once

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

/* Windows 콘솔 입출력과 내부 수신 버퍼 초기화 */
bool uartInit(void);

/*
 * 지정한 데이터를 콘솔에 출력한다.
 * ch는 다른 하드웨어 UART와 인터페이스를 맞추기 위한 채널 번호이다.
 * 반환값은 실제로 출력한 바이트 수이다.
 */
int uartWrite(uint8_t ch, uint8_t* p_data, uint32_t length);

/*
 * 키보드에서 데이터 1바이트를 읽는다.
 * 방향키는 ESC, '[', 방향 문자의 ANSI 시퀀스로 변환된다.
 * 현재 Windows 구현은 timeout을 적용하지 않고 키 입력까지 대기한다.
 */
bool uartReadBlock(uint8_t ch, uint8_t* p_data, uint32_t timeout);

