#include "main.h"
#include "led_control.h"

static LedControlState lamp_state = {1, 0, 300, 0};
static volatile uint16_t elapsed_led_ms;
static uint32_t last_key_scan_ms;
static uint8_t feedback_requested;
static uint8_t display_refresh_requested;
static uint8_t direction_key_last_read = 1;
static uint8_t run_key_last_read = 1;
static uint8_t direction_key_stable = 1;
static uint8_t run_key_stable = 1;
static uint32_t direction_key_change_ms;
static uint32_t run_key_change_ms;

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} LedOutput;

static const LedOutput led_outputs[3] = {
    {LED0_GPIO_Port, LED0_Pin},
    {LED1_GPIO_Port, LED1_Pin},
    {LED2_GPIO_Port, LED2_Pin}
};

static void LedControl_ShowCurrentLed(void)
{
    for (uint8_t led_number = 0; led_number < 3; led_number++)
    {
        GPIO_PinState led_state = led_number == lamp_state.led_index ? GPIO_PIN_SET : GPIO_PIN_RESET;
        HAL_GPIO_WritePin(led_outputs[led_number].port, led_outputs[led_number].pin, led_state);
    }
}

static void LedControl_ChangeDirection(void)
{
    lamp_state.reverse = !lamp_state.reverse;
    feedback_requested = 1;
}

static void LedControl_ToggleRun(void)
{
    lamp_state.running = !lamp_state.running;
    feedback_requested = 1;
}

void LedControl_Init(void)
{
    LedControl_ShowCurrentLed();
}

void LedControl_TimerTick(void)
{
    if (lamp_state.running)
    {
        elapsed_led_ms++;
    }
}

void LedControl_Process(void)
{
    if (lamp_state.running && elapsed_led_ms >= lamp_state.interval_ms)
    {
        elapsed_led_ms = 0;
        if (lamp_state.reverse)
        {
            lamp_state.led_index = lamp_state.led_index == 0 ? 2 : lamp_state.led_index - 1;
        }
        else
        {
            lamp_state.led_index = (lamp_state.led_index + 1) % 3;
        }
        LedControl_ShowCurrentLed();
        display_refresh_requested = 1;
    }
}

void LedControl_ScanKeys(void)
{
    uint32_t now = HAL_GetTick();
    uint8_t direction_key_read;
    uint8_t run_key_read;

    if (now - last_key_scan_ms < 5)
    {
        return;
    }
    last_key_scan_ms = now;

    direction_key_read = HAL_GPIO_ReadPin(DIRECTION_KEY_GPIO_Port, DIRECTION_KEY_Pin);
    run_key_read = HAL_GPIO_ReadPin(RUN_KEY_GPIO_Port, RUN_KEY_Pin);

    if (direction_key_read != direction_key_last_read)
    {
        direction_key_last_read = direction_key_read;
        direction_key_change_ms = now;
    }
    if (now - direction_key_change_ms >= 20 && direction_key_stable != direction_key_read)
    {
        direction_key_stable = direction_key_read;
        if (direction_key_stable == GPIO_PIN_RESET)
        {
            LedControl_ChangeDirection();
        }
    }

    if (run_key_read != run_key_last_read)
    {
        run_key_last_read = run_key_read;
        run_key_change_ms = now;
    }
    if (now - run_key_change_ms >= 20 && run_key_stable != run_key_read)
    {
        run_key_stable = run_key_read;
        if (run_key_stable == GPIO_PIN_RESET)
        {
            LedControl_ToggleRun();
        }
    }
}

void LedControl_SetState(uint8_t running, uint8_t reverse, uint16_t interval_ms)
{
    lamp_state.running = running;
    lamp_state.reverse = reverse;
    lamp_state.interval_ms = interval_ms;
    elapsed_led_ms = 0;
    feedback_requested = 1;
    display_refresh_requested = 1;
}

const LedControlState *LedControl_GetState(void)
{
    return &lamp_state;
}

uint8_t LedControl_TakeFeedbackRequest(void)
{
    uint8_t requested = feedback_requested;
    feedback_requested = 0;
    return requested;
}

uint8_t LedControl_TakeDisplayRefreshRequest(void)
{
    uint8_t requested = display_refresh_requested;
    display_refresh_requested = 0;
    return requested;
}
