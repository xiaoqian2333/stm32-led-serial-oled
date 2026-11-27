#include "led_control.h"
#include "serial_protocol.h"

#define SERIAL_RX_BUFFER_SIZE 32

static volatile uint8_t receive_buffer[SERIAL_RX_BUFFER_SIZE];
static volatile uint8_t receive_write_index;
static volatile uint8_t receive_read_index;
static LedCommandPacket command_packet;
static uint8_t packet_byte_count;

void SerialProtocol_Init(void)
{
    receive_write_index = 0;
    receive_read_index = 0;
    packet_byte_count = 0;
}

void SerialProtocol_ReceiveByte(uint8_t received_byte)
{
    receive_buffer[receive_write_index] = received_byte;
    receive_write_index = (receive_write_index + 1) % SERIAL_RX_BUFFER_SIZE;
}

static uint8_t SerialProtocol_ReadByte(uint8_t *received_byte)
{
    if (receive_read_index == receive_write_index)
    {
        return 0;
    }

    *received_byte = receive_buffer[receive_read_index];
    receive_read_index = (receive_read_index + 1) % SERIAL_RX_BUFFER_SIZE;
    return 1;
}

static uint8_t SerialProtocol_CheckPacket(void)
{
    uint16_t step_ms = (uint16_t)command_packet.step_low | ((uint16_t)command_packet.step_high << 8);
    uint16_t sum = command_packet.header + command_packet.run + command_packet.direction +
                   command_packet.step_low + command_packet.step_high;

    return command_packet.header == 0xAA &&
           command_packet.run <= 1 &&
           command_packet.direction <= 1 &&
           step_ms >= 100 && step_ms <= 2000 &&
           command_packet.checksum == (uint8_t)sum;
}

void SerialProtocol_Process(void)
{
    uint8_t received_byte;

    while (SerialProtocol_ReadByte(&received_byte))
    {
        if (packet_byte_count == 0)
        {
            if (received_byte == 0xAA)
            {
                command_packet.header = received_byte;
                packet_byte_count = 1;
            }
            continue;
        }

        ((uint8_t *)&command_packet)[packet_byte_count] = received_byte;
        packet_byte_count++;

        if (packet_byte_count == sizeof(command_packet))
        {
            if (SerialProtocol_CheckPacket())
            {
                uint16_t step_ms = (uint16_t)command_packet.step_low | ((uint16_t)command_packet.step_high << 8);
                LedControl_SetState(command_packet.run, command_packet.direction, step_ms);
            }
            packet_byte_count = 0;
        }
    }
}
