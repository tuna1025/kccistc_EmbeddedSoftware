#include <stdio.h>
#include <stdint.h>

/*=== Day 7: XOR Checksum Calculation ===

[TX] Sending Packet...
     Data: 0x01 0x04 0x10 0x20 0x30 0x40
     Calculated Checksum: 0x04

[RX] Receiving Normal Packet...
     >> Verification SUCCESS (Result: 0x00)

[RX] Receiving Corrupted Packet (Noise injected)...
     Corrupted Data: 0x01 0x04 0xEF 0x20 0x30 0x40 0x04
     >> Verification FAIL (Result: 0xFF)
     >> Error detected! Discarding packet.*/

uint8_t calChecksum(uint8_t *data, int size);
uint8_t verifyChecksum(uint8_t *packet, int size);
void printVerify(uint8_t res);

int main(int argc, char const *argv[])
{
    uint8_t data[] = {0x01, 0x04, 0x10, 0x20, 0x30, 0x40};
    uint8_t packet[sizeof(data) / sizeof(data[0]) + 1]; // 전송할 데이터

    for (int i = 0; i < sizeof(data) / sizeof(data[0]); i++)
        packet[i] = data[i]; // 패킷에 집어넣어 주기

    // 패킷에 체크섬 붙여주기
    packet[sizeof(packet) / sizeof(packet[0]) - 1] = calChecksum(data, sizeof(data) / sizeof(data[0]));

    //====== 출력 =======
    printf("=== Day 7: XOR Checksum Calculation ===\n\n");

    // TX
    printf("[TX] Sending Packet...\n");
    printf("    Data: ");
    //전송할 데이터 출력
    for (int i = 0; i < sizeof(data) / sizeof(data[0]); i++)
        printf("0x%02X ", packet[i]);
    printf("\n    Calculated Checksum: 0x%02X\n\n", packet[sizeof(packet) / sizeof(packet[0]) - 1]);

    // Normal RX
    printf("[RX] Receiving Normal Packet...\n");
    uint8_t res = verifyChecksum(packet, sizeof(packet) / sizeof(packet[0]));
    printVerify(res);

    // Noise RX
    printf("[RX] Receiving Corrupted Packet (Noise injected)...\n");
    printf("    Corrupted Data: ");
    packet[2] = 0xEF; // 노이즈로 교체

    // 노이즈 적용된 패킷 전송
    for (int i = 0; i < sizeof(packet) / sizeof(packet[0]); i++)
        printf("0x%02X ", packet[i]);
    printf("\n");

    res = verifyChecksum(packet, sizeof(packet) / sizeof(packet[0]));

    printVerify(res);

    return 0;
}

void printVerify(uint8_t res)
{
    if (!res)
    {
        printf("    >> Verification SUCCESS (Result: 0x%02X)\n\n", res);
    }
    else
    {
        printf("    >> Verification FAIL (Result: 0x%02X)\n", res);
        printf("    >> Error detected! Discarding packet.\n\n");
    }
}

uint8_t calChecksum(uint8_t *data, int size)
{
    uint8_t checksum = 0;
    for (int i = 0; i < size; i++)
    {
        checksum ^= data[i];
    }

    return checksum;
}

uint8_t verifyChecksum(uint8_t *packet, int size)
{
    uint8_t checksum = 0;
    for (int i = 0; i < size; i++)
    {
        checksum ^= packet[i];
    }

    return checksum;
}
