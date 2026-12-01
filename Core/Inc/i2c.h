

#ifndef INC_I2C_H_
#define INC_I2C_H_

#include "main.h"

/* BH1750 sensor functions */
HAL_StatusTypeDef BH1750_Init(void);
HAL_StatusTypeDef BH1750_ReadRaw(uint16_t *raw);
HAL_StatusTypeDef BH1750_ReadLux(float *lux);

/* LED PWM functions */
void LED_SetBrightness(uint8_t brightness);
uint8_t Get_LED_Brightness(float lux);

/* FreeRTOS task */
void BH1750_Task(void *argument);


#endif /* INC_I2C_H_ */
