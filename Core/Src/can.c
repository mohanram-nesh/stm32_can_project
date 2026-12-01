#include "can.h"
#include "uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "stdio.h"

/* CAN received frame structure */
typedef struct
{
    CAN_RxHeaderTypeDef header;
    uint8_t data[8];

} can_frame;

/* CAN queue */
static QueueHandle_t CAN_Queue;

/* CAN Filter Configuration */
void CAN_Filter_Init(void)
{
    CAN_FilterTypeDef canfilter;

    canfilter.FilterActivation = ENABLE;
    canfilter.FilterBank = 0;
    canfilter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
    canfilter.FilterIdHigh = 0x0000;
    canfilter.FilterIdLow = 0x0000;
    canfilter.FilterMaskIdHigh = 0x0000;
    canfilter.FilterMaskIdLow = 0x0000;
    canfilter.FilterMode = CAN_FILTERMODE_IDMASK;
    canfilter.FilterScale = CAN_FILTERSCALE_32BIT;
    canfilter.SlaveStartFilterBank = 14;

    HAL_CAN_ConfigFilter(&hcan1, &canfilter);
}

/* Initialize CAN queue */
uint8_t CAN_Queue_Init(void)
{
    CAN_Queue = xQueueCreate(20, sizeof(can_frame));

    if (CAN_Queue == NULL)
    {
        return 0;
    }

    return 1;
}

void can_rx_Task(void *argument)
{
    can_frame CAN_data_Frame;// struct variable

    while (1)
    {
        if (HAL_CAN_GetRxFifoFillLevel(&hcan1,CAN_RX_FIFO0) > 0)//check the fifo, whether can data is received or not
        {
        	 if (HAL_CAN_GetRxMessage(&hcan1,CAN_RX_FIFO0, &CAN_data_Frame.header,CAN_data_Frame.data) == HAL_OK)//it reads the can rx meassage
            {
                xQueueSend(CAN_Queue,&CAN_data_Frame,0);//send received CAN frame to queue

            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void UART_print_Task(void *argument)
{
    can_frame received_Frame;// struct variable
    char uart_msg[150];
    while (1)
    {
        if (xQueueReceive(CAN_Queue,&received_Frame,portMAX_DELAY) == pdPASS)
        {
            uint32_t id;

            if (received_Frame.header.IDE == CAN_ID_STD)
            {
                id = received_Frame.header.StdId;
            }
            else
            {
                id = received_Frame.header.ExtId;
            }

            int len = snprintf(uart_msg,sizeof(uart_msg),"CAN ID: 0x%03lX | DLC: %lu | DATA: ",(unsigned long)id,(unsigned long)received_Frame.header.DLC);
            //can data's are used to print
            for (uint8_t i = 0;i < received_Frame.header.DLC && i < 8;i++)
            {
                len += snprintf(&uart_msg[len],sizeof(uart_msg) - len,"%02X ",received_Frame.data[i]);
            }

                len += snprintf(&uart_msg[len],sizeof(uart_msg) - len,"\r\n");

                UART_SendMessage(uart_msg);


        }
    }
}
