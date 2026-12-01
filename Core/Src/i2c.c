
#include "i2c.h"
#include "uart.h"

#include "FreeRTOS.h"
#include "task.h"
#include "stdio.h"

/* BH1750 configuration */
#define BH1750_ADDRESS       (0x23 << 1)
#define BH1750_POWER_ON      0x01
#define BH1750_RESET         0x07
#define BH1750_CONT_H_RES    0x10
#define BH1750_MEASURE_TIME  180

/* Send command to BH1750 */
HAL_StatusTypeDef BH1750_WriteCommand(uint8_t command)
{
    return HAL_I2C_Master_Transmit(&hi2c1, BH1750_ADDRESS, &command, 1, 100);
}

/* Initialize BH1750 */
HAL_StatusTypeDef BH1750_Init(void)
{
    if (HAL_I2C_IsDeviceReady(&hi2c1, BH1750_ADDRESS, 3, 100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    vTaskDelay(pdMS_TO_TICKS(10));

    if (BH1750_WriteCommand(BH1750_POWER_ON) != HAL_OK)
        return HAL_ERROR;

    vTaskDelay(pdMS_TO_TICKS(10));

    if (BH1750_WriteCommand(BH1750_RESET) != HAL_OK)
        return HAL_ERROR;

    vTaskDelay(pdMS_TO_TICKS(10));

    if (BH1750_WriteCommand(BH1750_CONT_H_RES) != HAL_OK)
        return HAL_ERROR;

    vTaskDelay(pdMS_TO_TICKS(BH1750_MEASURE_TIME));

    return HAL_OK;
}

/* BH1750 FreeRTOS task */
void BH1750_Task(void *argument)
{
    (void)argument;

    char message[100];
    float lux;
    uint8_t brightness;

    /* Initialize BH1750 */
    if (BH1750_Init() == HAL_OK)
    {
        UART_SendMessage("BH1750 Initialized Successfully\r\n");
    }
    else
    {
        UART_SendMessage("BH1750 Initialization Failed\r\n");
        LED_SetBrightness(0);
        vTaskDelete(NULL);
    }

    while (1)
    {
        if (BH1750_ReadLux(&lux) == HAL_OK)
        {
            /* Calculate LED brightness */
            brightness = Get_LED_Brightness(lux);

            /* Update PWM */
            LED_SetBrightness(brightness);

            /* Prepare UART message */
            snprintf(message, sizeof(message),"Lux: %.2f | LED Brightness: %u%%\r\n",(double)lux,(unsigned int)brightness);

            UART_SendMessage(message);
        }
        else
        {
            LED_SetBrightness(0);
            UART_SendMessage("BH1750 Read Error\r\n");
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

/* Read raw sensor data */
HAL_StatusTypeDef BH1750_ReadRaw(uint16_t *raw_data)
{
    uint8_t rx_data[2];

    if (raw_data == NULL)
        return HAL_ERROR;

    if (HAL_I2C_Master_Receive(&hi2c1,
                               BH1750_ADDRESS,
                               rx_data,
                               2,
                               100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    *raw_data = ((uint16_t)rx_data[0] << 8) | rx_data[1];

    return HAL_OK;
}

/* Convert raw data into lux */
HAL_StatusTypeDef BH1750_ReadLux(float *lux)
{
    uint16_t raw_data;

    if (lux == NULL)
        return HAL_ERROR;

    if (BH1750_ReadRaw(&raw_data) != HAL_OK)
        return HAL_ERROR;

    *lux = (float)raw_data / 1.2f;

    return HAL_OK;
}

/* Set LED PWM brightness */
void LED_SetBrightness(uint8_t brightness)
{
    if (brightness > 100)
        brightness = 100;

    uint32_t pwm_value =
        ((htim4.Init.Period + 1U) * brightness) / 100U;

    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, pwm_value);
}

/* Calculate LED brightness based on lux */
uint8_t Get_LED_Brightness(float lux)
{
    if (lux <= 50.0f)
        return 0;
    else if (lux <= 100.0f)
        return 20;
    else if (lux <= 300.0f)
        return 40;
    else if (lux <= 600.0f)
        return 60;
    else if (lux <= 1000.0f)
        return 80;
    else
        return 100;
}
