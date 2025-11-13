#include "led.h"
#include "delay.h"
#include "key.h"
#include "sys.h"
#include "usart.h"
#include "oled.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"
#include "semphr.h"
#include "string.h"
#include "App_oled.h"
#include "App_uart.h"
#include "App_key.h"
#include "flash.h"
#include "App_nvdm.h"


void Creat_Function( void );

#define Uart_Task_Priority (3)
#define OLED_Task_Priority (2)
#define NVDM_Task_Priority (5)
#define Key_Task_Priority (4)
#define UART_STACK_SIZE (50)
#define OLED_STACK_SIZE (50)
#define KEY_STACK_SIZE 	(50)
#define NVDM_STACK_SIZE (150)
#define UART_TASK_LOG ("Uart_Task_log")
#define OLED_TASK_LOG ("Oled_Task_log")
#define KEY_TASK_LOG  ("Key_Task_log")
#define NVDM_TASK_LOG  ("NVDM_Task_log")

QueueHandle_t xQueue = NULL;

int main(void)
{
	// OLED_ShowChinese(u8 x,u8 y,u8 num,u8 size1,u8 mode)
	// x,y:???? num:??????? mode:0,????;1,????
	// OLED_ShowChinese(0,32,0,16,1); //?
	// OLED_ShowChinese(32,32,1,16,1);//?
	// OLED_ShowChinese(64,32,2,16,1);//?
	// OLED_ShowChinese(96,32,3,16,1);//?
	delay_init();									// 延时函数初始化
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); // 设置NVIC中断分组2:2位抢占优先级，2位响应优先级
	uart1_init(115200);								// 串口初始化为115200
	// uart3_init(9600);
	LED_Init(); // LED端口初始化
	KEY_Init(); // 初始化与按键连接的硬件接口
	OLED_Init();
	W25QXX_Init(); // 初始化W25QXX
	xQueue = xQueueCreate(50, 1);
    if( xQueue == NULL )
    {
        /* Queue was not created and must not be used. */
		printf("Queue was not created and must not be used\n"); 
    }
	Creat_Function();
	vTaskStartScheduler(); // 开启任务调度
	for (;;)
		;
}

TaskHandle_t Key_Task_xHandle = NULL;

/* Function that creates a task. */
void Creat_Function( void )
{
    BaseType_t Uart_Task_xReturned;
	BaseType_t OLED_Task_xReturned;
	BaseType_t Key_Task_xReturned;
	BaseType_t Nvdm_Task_xReturned;

    /* Create the task, storing the handle. */
    Uart_Task_xReturned = xTaskCreate(
					App_Uart_Task,       /* Function that implements the task. */
                    "UART",          /* Text name for the task. */
                    UART_STACK_SIZE,      /* Stack size in words, not bytes. */
                    (void *)UART_TASK_LOG,    /* Parameter passed into the task. */
                    Uart_Task_Priority,/* Priority at which the task is created. */
                    &Uart_Task_xHandle );      /* Used to pass out the created task's handle. */
	if(Uart_Task_xReturned)
	{
		printf("Creat App_Uart_Task sucessful\n");  
	}
	else
	{
		printf("Creat App_Uart_Task falied\n");  
	}
	
	// /* Create the task, storing the handle. */
    // Nvdm_Task_xReturned = xTaskCreate(
	// 				App_Nvdm_Task,       /* Function that implements the task. */
    //                 "NVDM",          /* Text name for the task. */
    //                 NVDM_STACK_SIZE,      /* Stack size in words, not bytes. */
    //                 (void *)NVDM_TASK_LOG,    /* Parameter passed into the task. */
    //                 NVDM_Task_Priority,/* Priority at which the task is created. */
    //                 &Nvdm_Task_xHandle );      /* Used to pass out the created task's handle. */
	// if(Nvdm_Task_xReturned)
	// {
	// 	printf("Creat App_Nvdm_Task sucessful\n");  
	// }
	// else
	// {
	// 	printf("Creat App_Nvdm_Task falied\n");  
	// }

    /* Create the task, storing the handle. */
    OLED_Task_xReturned = xTaskCreate(
					App_OLED_Task,       /* Function that implements the task. */
                    "OLED",          /* Text name for the task. */
                    OLED_STACK_SIZE,      /* Stack size in words, not bytes. */
                    (void *)OLED_TASK_LOG,    /* Parameter passed into the task. */
                    OLED_Task_Priority,/* Priority at which the task is created. */
                    &OLED_Task_xHandle );      /* Used to pass out the created task's handle. */
	if(OLED_Task_xReturned)
	{
		printf("Creat App_OLED_Task sucessful\n");  
	}
	else
	{
		printf("Creat App_OLED_Task falied\n");  
	}

	/* Create the task, storing the handle. */
    Key_Task_xReturned = xTaskCreate(
					App_Key_Task,       /* Function that implements the task. */
                    "App_Key",          /* Text name for the task. */
                    KEY_STACK_SIZE,      /* Stack size in words, not bytes. */
                    (void *)KEY_TASK_LOG,    /* Parameter passed into the task. */
                    Key_Task_Priority,/* Priority at which the task is created. */
                    &Key_Task_xHandle );      /* Used to pass out the created task's handle. */
	if(Key_Task_xReturned)
	{
		printf("Creat App_Key_Task sucessful\n");  
	}
	else
	{
		printf("Creat App_Key_Task falied\n");  
	}
}



