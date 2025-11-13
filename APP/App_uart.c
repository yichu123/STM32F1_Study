#include "App_uart.h"
#include "delay.h"
#include "led.h"
#include "oled.h"


TaskHandle_t Uart_Task_xHandle = NULL;
xSemaphoreHandle xSemaphore_For_Printf = NULL;
int Uart_count = 0;

void APP_Usart_SendString(USART_TypeDef *pUSARTx, char *str)
{
    unsigned int k = 0;
    do
    {
        USART_SendData(pUSARTx, *(str + k));
        k++;
    } while (*(str + k) != '\0');

    /* 等待发送完成 */
    while (USART_GetFlagStatus(pUSARTx, USART_FLAG_TC) == RESET)
        ;
}

 /* Task to be created. */
void App_Uart_Task(void *pvParameters)
{
    /* The parameter value is expected to be 1 as 1 is passed in the
       pvParameters value in the call to xTaskCreate() below. */

    // configASSERT( ( ( uint32_t ) pvParameters ) == 1 );
      u16 t;
      u16 len;
    //  u16 times=0;
    while (1)
    {
        printf("uart task\r\n");
        if (Uart_count == 1000)
        {
            Uart_count = 0;
        }
        //APP_Printf_func("\r\nUart_Task is running!\r\n", pvParameters, Uart_count, "Uart_count is");
        
        Uart_count++;

        if (USART1_RX_STA & 0x8000)
        {
            printf("USART1_RX_STA! \r\n");
            len = USART1_RX_STA & 0x3fff; // 得到此次接收到的数据长度
            for (t = 0; t < len; t++)
            {
                 USART_SendData(USART3, USART1_RX_BUF[t]); // 向串口3发送数据
                 while (USART_GetFlagStatus(USART3, USART_FLAG_TC) != SET)
                     ; // 等待发送结束
                USART_SendData(USART1, USART1_RX_BUF[t]); // 向串口1发送数据
                while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                    ; // 等待发送结束
            }
            printf("\r\n\r\n");//插入换行
            USART1_RX_STA = 0;
        }
        if (HC60_RX_STA & 0x8000)
        {
            printf("HC60_RX_STA! \r\n");
            len = HC60_RX_STA & 0x3fff; // 得到此次接收到的数据长度
            for (t = 0; t < len; t++)
            {
                USART_SendData(USART1, HC60_RX_BUF[t]); // 向串口1发送数据
                while (USART_GetFlagStatus(USART1, USART_FLAG_TC) != SET)
                    ; // 等待发送结束
            }
            printf("\r\n\r\n");//插入换行
            HC60_RX_STA = 0;
        }

        //APP_Printf_func("\r\nUart_Task is running!\r\n", pvParameters, Uart_count, "Uart_count is");
        vTaskDelay(1000);
    }
}

 void APP_Printf_func(char *string, void *pvParameters, int data, char *DataString)
 {
     if (pvParameters == NULL)
     {
         return;
     }

     /* Create a mutex type semaphore. */
     if (xSemaphore_For_Printf == NULL)
     {
         xSemaphore_For_Printf = xSemaphoreCreateMutex();
     }
     else
     {
         if (xSemaphoreTake(xSemaphore_For_Printf, (TickType_t)200) == pdTRUE)
         {
             printf("\r\nHere is %s : ", (char *)pvParameters);
             if (string != NULL)
             {
                 printf("%s", string);
             }
             if (DataString != NULL)
             {
                 printf("%s %d\r\n", DataString, data);
             }
             xSemaphoreGive(xSemaphore_For_Printf);
         }
     }
 }

