#include "main.h"
#include "software_i2c.h"

static void SoftwareI2C_Delay(void)
{
    for (volatile uint8_t delay_count = 0; delay_count < 12; delay_count++)
    {
    }
}

static void SoftwareI2C_SetClock(GPIO_PinState level)
{
    HAL_GPIO_WritePin(OLED_SCL_GPIO_Port, OLED_SCL_Pin, level);
}

static void SoftwareI2C_SetData(GPIO_PinState level)
{
    HAL_GPIO_WritePin(OLED_SDA_GPIO_Port, OLED_SDA_Pin, level);
}

void SoftwareI2C_Init(void)
{
    SoftwareI2C_SetClock(GPIO_PIN_SET);
    SoftwareI2C_SetData(GPIO_PIN_SET);
}

void SoftwareI2C_Start(void)
{
    SoftwareI2C_SetData(GPIO_PIN_SET);
    SoftwareI2C_SetClock(GPIO_PIN_SET);
    SoftwareI2C_Delay();
    SoftwareI2C_SetData(GPIO_PIN_RESET);
    SoftwareI2C_Delay();
    SoftwareI2C_SetClock(GPIO_PIN_RESET);
}

void SoftwareI2C_Stop(void)
{
    SoftwareI2C_SetClock(GPIO_PIN_RESET);
    SoftwareI2C_SetData(GPIO_PIN_RESET);
    SoftwareI2C_Delay();
    SoftwareI2C_SetClock(GPIO_PIN_SET);
    SoftwareI2C_Delay();
    SoftwareI2C_SetData(GPIO_PIN_SET);
}

void SoftwareI2C_WriteByte(uint8_t data)
{
    for (uint8_t bit_index = 0; bit_index < 8; bit_index++)
    {
        SoftwareI2C_SetData((data & 0x80) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        SoftwareI2C_Delay();
        SoftwareI2C_SetClock(GPIO_PIN_SET);
        SoftwareI2C_Delay();
        SoftwareI2C_SetClock(GPIO_PIN_RESET);
        data <<= 1;
    }
    SoftwareI2C_SetData(GPIO_PIN_SET);
}

uint8_t SoftwareI2C_WaitAck(void)
{
    uint8_t acknowledged;

    SoftwareI2C_SetData(GPIO_PIN_SET);
    SoftwareI2C_SetClock(GPIO_PIN_SET);
    SoftwareI2C_Delay();
    acknowledged = HAL_GPIO_ReadPin(OLED_SDA_GPIO_Port, OLED_SDA_Pin) == GPIO_PIN_RESET;
    SoftwareI2C_SetClock(GPIO_PIN_RESET);
    return acknowledged;
}
