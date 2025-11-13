
#include "FreeRTOS.h"
#include "queue.h"
#include "App_nvdm.h"
#include "delay.h"
#include "App_uart.h"

#define FLASH_SIZE (128*1024*1024)

TaskHandle_t OLED_Task_xHandle = NULL;
extern QueueHandle_t xQueue;
static u8 receive_data[50];
const u8 TEXT_Buffer[]={"ELITE STM32 SPI TEST"};
static u8 write_flag = 0;

/* Task to be created. */
void App_Nvdm_Task(void *pvParameters)
{
    u8 datatemp[sizeof(TEXT_Buffer)] = {0};
    printf("NVDM task runing\r\n");
    // if( xQueue != NULL )
    // {
    //     /* Receive a message from the created queue to hold complex struct AMessage
    //        structure. Block for 10 ticks if a message is not immediately available.
    //        The value is read into a struct AMessage variable, so after calling
    //        xQueueReceive() xRxedStructure will hold a copy of xMessage. */
    //     if( xQueueReceive( xQueue,
    //                        receive_data,
    //                        ( TickType_t ) 100 ) == pdPASS )
    //     {
    //         printf("NVDM task received data: %c%c%c%c%c%c\r\n", receive_data[0],receive_data[1],receive_data[2],receive_data[3],receive_data[4],receive_data[5]);
    //         W25QXX_Write((u8*)TEXT_Buffer,FLASH_SIZE-100,sizeof(TEXT_Buffer));			//从倒数第100个地址处开始,写入SIZE长度的数据
    //     }
    //     W25QXX_Read(datatemp,FLASH_SIZE-100,sizeof(TEXT_Buffer));
    //     printf("NVDM task read data: %s\r\n",datatemp);
    // }
    if (write_flag == 0)
    {
        W25QXX_Write((u8 *)TEXT_Buffer, FLASH_SIZE - 100, sizeof(TEXT_Buffer)); // 从倒数第100个地址处开始,写入SIZE长度的数据
        write_flag = 1;
        W25QXX_Read(datatemp, FLASH_SIZE - 100, sizeof(TEXT_Buffer));
    }
    printf("NVDM task read data: %s\r\n", datatemp);
    vTaskDelay(1000);
}
