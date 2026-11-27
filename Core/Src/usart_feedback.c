#include "led_control.h"
#include "main.h"
#include "usart_feedback.h"

static char transmit_buffer[48];
static volatile uint8_t transmit_busy;
static volatile uint8_t feedback_pending;

void UsartFeedback_Request(void)
{
    feedback_pending = 1;
}

static uint8_t UsartFeedback_AppendNumber(char *buffer, uint16_t number)
{
    char digits[5];
    uint8_t digit_count = 0;
    do
    {
        digits[digit_count++] = '0' + number % 10;
        number /= 10;
    } while (number != 0);

    for (uint8_t digit_index = digit_count; digit_index > 0; digit_index--)
    {
        *buffer++ = digits[digit_index - 1];
    }
    return digit_count;
}

static uint16_t UsartFeedback_FormatState(void)
{
    const LedControlState *state = LedControl_GetState();
    char *output = transmit_buffer;

    const char *state_text = state->running ? "STATE=RUN,DIR=" : "STATE=PAUSE,DIR=";
    while (*state_text)
    {
        *output++ = *state_text++;
    }
    state_text = state->reverse ? "REV,STEP=" : "FWD,STEP=";
    while (*state_text)
    {
        *output++ = *state_text++;
    }
    output += UsartFeedback_AppendNumber(output, state->interval_ms);
    state_text = ",LED=";
    while (*state_text)
    {
        *output++ = *state_text++;
    }
    output += UsartFeedback_AppendNumber(output, state->led_index + 1);
    *output++ = '\r';
    *output++ = '\n';
    *output = '\0';
    return (uint16_t)(output - transmit_buffer);
}

void UsartFeedback_Process(void)
{
    if (!transmit_busy && feedback_pending)
    {
        uint16_t message_length = UsartFeedback_FormatState();
        feedback_pending = 0;
        transmit_busy = 1;
        HAL_UART_Transmit_DMA(&huart1, (uint8_t *)transmit_buffer, message_length);
    }
}

void UsartFeedback_TransmitComplete(void)
{
    transmit_busy = 0;
}
