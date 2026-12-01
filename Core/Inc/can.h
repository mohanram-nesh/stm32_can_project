
#ifndef INC_CAN_H_
#define INC_CAN_H_

#include "main.h"

/* CAN initialization */
void CAN_Filter_Init(void);
uint8_t CAN_Queue_Init(void);

/* FreeRTOS tasks */
void can_rx_Task(void *argument);
void UART_print_Task(void *argument);


#endif /* INC_CAN_H_ */
