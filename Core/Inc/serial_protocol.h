#ifndef SERIAL_PROTOCOL_H
#define SERIAL_PROTOCOL_H

#include <stdint.h>

typedef struct
{
    uint8_t header;
    uint8_t run;
    uint8_t direction;
    uint8_t step_low;
    uint8_t step_high;
    uint8_t checksum;
} LedCommandPacket;

void SerialProtocol_Init(void);
void SerialProtocol_ReceiveByte(uint8_t received_byte);
void SerialProtocol_Process(void);

#endif
