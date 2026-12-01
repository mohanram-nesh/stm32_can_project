
#ifndef INC_UART_H_
#define INC_UART_H_

#include "main.h"

/* UART functions */
uint8_t UART_InitMutex(void);
void UART_SendMessage(char *message);

/* UART FreeRTOS task */
void UART_rx_Task(void *argument);

/* Command processing */
void Process_Command(char *command);

/* LED control */
void LED_Control(uint8_t state);

#endif /* INC_UART_H_ */
