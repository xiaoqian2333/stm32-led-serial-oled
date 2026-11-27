#ifndef SSD1306_OLED_H
#define SSD1306_OLED_H

#include <stdint.h>

void Ssd1306_Init(void);
void Ssd1306_ShowState(uint8_t running, uint8_t reverse, uint16_t interval_ms, uint8_t led_number);

#endif
