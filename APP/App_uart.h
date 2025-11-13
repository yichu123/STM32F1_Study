#ifndef __APP_UART_H
#define __APP_UART_H	
 
#include "FreeRTOS.h"
#include "semphr.h"
#include "usart.h"

void App_Uart_Task( void * pvParameters );
void APP_Printf_func( char * string,void * pvParameters , int data, char * DataString);
void APP_Usart_SendString(USART_TypeDef *pUSARTx, char *str);

extern TaskHandle_t Uart_Task_xHandle;
extern xSemaphoreHandle xSemaphore_For_Printf;

#endif

