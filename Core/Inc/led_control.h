#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include <stdint.h>

typedef struct
{
    uint8_t running;
    uint8_t reverse;
    uint16_t interval_ms;
    uint8_t led_index;
} LedControlState;

void LedControl_Init(void);
void LedControl_TimerTick(void);
void LedControl_Process(void);
void LedControl_ScanKeys(void);
void LedControl_SetState(uint8_t running, uint8_t reverse, uint16_t interval_ms);
const LedControlState *LedControl_GetState(void);
uint8_t LedControl_TakeFeedbackRequest(void);
uint8_t LedControl_TakeDisplayRefreshRequest(void);

#endif
