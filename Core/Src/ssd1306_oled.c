#include "software_i2c.h"
#include "ssd1306_oled.h"

#define OLED_ADDRESS_WRITE 0x78
#define OLED_WIDTH 128
#define OLED_HEIGHT 64

static uint8_t display_buffer[OLED_WIDTH * OLED_HEIGHT / 8];

static const uint8_t *Ssd1306_GetGlyph(char character)
{
    static const uint8_t glyphs[37][5] = {
        {0x00,0x00,0x00,0x00,0x00}, {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36},
        {0x3E,0x41,0x41,0x41,0x22}, {0x7F,0x41,0x41,0x22,0x1C}, {0x7F,0x49,0x49,0x49,0x41},
        {0x7F,0x09,0x09,0x09,0x01}, {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,0x08,0x08,0x08,0x7F},
        {0x00,0x41,0x7F,0x41,0x00}, {0x20,0x40,0x41,0x3F,0x01}, {0x7F,0x08,0x14,0x22,0x41},
        {0x7F,0x40,0x40,0x40,0x40}, {0x7F,0x02,0x0C,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F},
        {0x3E,0x41,0x41,0x41,0x3E}, {0x7F,0x09,0x09,0x09,0x06}, {0x3E,0x41,0x51,0x21,0x5E},
        {0x7F,0x09,0x19,0x29,0x46}, {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01},
        {0x3F,0x40,0x40,0x40,0x3F}, {0x1F,0x20,0x40,0x20,0x1F}, {0x7F,0x20,0x18,0x20,0x7F},
        {0x63,0x14,0x08,0x14,0x63}, {0x03,0x04,0x78,0x04,0x03}, {0x61,0x51,0x49,0x45,0x43},
        {0x3E,0x51,0x49,0x45,0x3E}, {0x00,0x42,0x7F,0x40,0x00}, {0x42,0x61,0x51,0x49,0x46},
        {0x21,0x41,0x45,0x4B,0x31}, {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39},
        {0x3C,0x4A,0x49,0x49,0x30}, {0x01,0x71,0x09,0x05,0x03}, {0x36,0x49,0x49,0x49,0x36},
        {0x06,0x49,0x49,0x29,0x1E}
    };
    static const uint8_t punctuation[5] = {0x00, 0x36, 0x36, 0x00, 0x00};

    if (character == ':')
    {
        return punctuation;
    }
    if (character >= 'A' && character <= 'Z')
    {
        return glyphs[character - 'A' + 1];
    }
    if (character >= '0' && character <= '9')
    {
        return glyphs[character - '0' + 27];
    }
    return glyphs[0];
}

static void Ssd1306_WriteCommand(uint8_t command)
{
    SoftwareI2C_Start();
    SoftwareI2C_WriteByte(OLED_ADDRESS_WRITE);
    SoftwareI2C_WaitAck();
    SoftwareI2C_WriteByte(0x00);
    SoftwareI2C_WaitAck();
    SoftwareI2C_WriteByte(command);
    SoftwareI2C_WaitAck();
    SoftwareI2C_Stop();
}

static void Ssd1306_WritePage(uint8_t page)
{
    SoftwareI2C_Start();
    SoftwareI2C_WriteByte(OLED_ADDRESS_WRITE);
    SoftwareI2C_WaitAck();
    SoftwareI2C_WriteByte(0x40);
    SoftwareI2C_WaitAck();
    for (uint16_t column = 0; column < OLED_WIDTH; column++)
    {
        SoftwareI2C_WriteByte(display_buffer[page * OLED_WIDTH + column]);
        SoftwareI2C_WaitAck();
    }
    SoftwareI2C_Stop();
}

static void Ssd1306_DrawCharacter(uint8_t x, uint8_t y, char character)
{
    const uint8_t *glyph = Ssd1306_GetGlyph(character);
    for (uint8_t column = 0; column < 5; column++)
    {
        display_buffer[y * OLED_WIDTH + x + column] = glyph[column];
    }
}

static void Ssd1306_DrawText(uint8_t x, uint8_t page, const char *text)
{
    while (*text)
    {
        Ssd1306_DrawCharacter(x, page, *text++);
        x += 6;
    }
}

static void Ssd1306_DrawNumber(uint8_t x, uint8_t page, uint16_t number)
{
    char digits[5];
    uint8_t digit_count = 0;
    do
    {
        digits[digit_count++] = '0' + number % 10;
        number /= 10;
    } while (number != 0);

    while (digit_count != 0)
    {
        Ssd1306_DrawCharacter(x, page, digits[--digit_count]);
        x += 6;
    }
}

static void Ssd1306_UpdateScreen(void)
{
    for (uint8_t page = 0; page < OLED_HEIGHT / 8; page++)
    {
        Ssd1306_WriteCommand(0xB0 | page);
        Ssd1306_WriteCommand(0x00);
        Ssd1306_WriteCommand(0x10);
        Ssd1306_WritePage(page);
    }
}

void Ssd1306_Init(void)
{
    static const uint8_t initialization_commands[] = {
        0xAE, 0x20, 0x02, 0xB0, 0xC8, 0x00, 0x10, 0x40, 0x81, 0x7F,
        0xA1, 0xA6, 0xA8, 0x3F, 0xA4, 0xD3, 0x00, 0xD5, 0x80, 0xD9,
        0xF1, 0xDA, 0x12, 0xDB, 0x40, 0x8D, 0x14, 0xAF
    };

    for (uint8_t command_index = 0; command_index < sizeof(initialization_commands); command_index++)
    {
        Ssd1306_WriteCommand(initialization_commands[command_index]);
    }
}

void Ssd1306_ShowState(uint8_t running, uint8_t reverse, uint16_t interval_ms, uint8_t led_number)
{
    for (uint16_t pixel_index = 0; pixel_index < sizeof(display_buffer); pixel_index++)
    {
        display_buffer[pixel_index] = 0;
    }

    Ssd1306_DrawText(0, 0, running ? "STATE: RUN" : "STATE: PAUSE");
    Ssd1306_DrawText(0, 2, reverse ? "DIR: REV" : "DIR: FWD");
    Ssd1306_DrawText(0, 4, "STEP:");
    Ssd1306_DrawNumber(36, 4, interval_ms);
    Ssd1306_DrawText(66, 4, "MS");
    Ssd1306_DrawText(0, 6, "LED:");
    Ssd1306_DrawNumber(30, 6, led_number);
    Ssd1306_UpdateScreen();
}
