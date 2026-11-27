#ifndef SOFTWARE_I2C_H
#define SOFTWARE_I2C_H

#include <stdint.h>

void SoftwareI2C_Init(void);
void SoftwareI2C_Start(void);
void SoftwareI2C_Stop(void);
void SoftwareI2C_WriteByte(uint8_t data);
uint8_t SoftwareI2C_WaitAck(void);

#endif
