
#include "main.h"
#include "uart.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "string.h"
#include "stdio.h"

/* Private UART mutex */
static SemaphoreHandle_t uartMutex;

uint8_t ch;
char rx_data[20];
uint16_t uart_index = 0;

/* Initialize UART mutex */
uint8_t UART_InitMutex(void)
{
    uartMutex = xSemaphoreCreateMutex();

    if (uartMutex == NULL)
    {
        return 0;
    }

    return 1;
}


/* UART transmission function */
void UART_SendMessage(char *message)
{
    if (uartMutex != NULL)
    {
        xSemaphoreTake(uartMutex, portMAX_DELAY);

        HAL_UART_Transmit(&huart2,
                          (uint8_t *)message,
                          strlen(message),
                          1000);

        xSemaphoreGive(uartMutex);
    }
}

void UART_rx_Task(void *argument)
{
    (void)argument;

    while (1)
    {
        if (HAL_UART_Receive(&huart2, &ch, 1, HAL_MAX_DELAY) == HAL_OK)
        {
            if (ch == '\r' || ch == '\n')
            {
                if (uart_index > 0)
                {
                    rx_data[uart_index] = '\0';

                    Process_Command(rx_data);

                    uart_index = 0;
                }
            }
            else
            {
                if (uart_index < sizeof(rx_data) - 1)
                {
                    rx_data[uart_index++] = ch;
                }
                else
                {
                    uart_index = 0;
                    UART_SendMessage("\r\nBuffer overflow\r\n");
                }
            }
        }
    }
}

void Process_Command(char *command)
{
    if (strcmp(command, "LEDON") == 0)
    {
        LED_Control(1);
        UART_SendMessage("LED ON\r\n");
    }
    else if (strcmp(command, "LEDOFF") == 0)
    {
        LED_Control(0);
        UART_SendMessage("LED OFF\r\n");
    }
    else if (strcmp(command, "LEDTOGGLE") == 0)
    {
        LED_Control(2);
        UART_SendMessage("LED TOGGLE\r\n");
    }
    else if (strcmp(command, "UART") == 0)
    {
        UART_SendMessage("UART_initialized\r\n");
    }
    else if (strcmp(command, "CAN") == 0)
    {
        UART_SendMessage("CAN_initialized\r\n");
    }
    else
    {
        UART_SendMessage("Invalid command\r\n");
    }
}

void LED_Control(uint8_t state)
{
    if (state == 1)
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);

    else if (state == 0)
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_RESET);

    else if (state == 2)
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
}
