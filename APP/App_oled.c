#include "App_oled.h"
#include "oled.h"
#include "delay.h"
#include "App_uart.h"

TaskHandle_t Nvdm_Task_xHandle = NULL;

 /* Task to be created. */
 void App_OLED_Task( void * pvParameters )
 {
	 /* The parameter value is expected to be 1 as 1 is passed in the
		pvParameters value in the call to xTaskCreate() below. */
 
	 //configASSERT( ( ( uint32_t ) pvParameters ) == 1 );
	 while(1)
	 {
		//OLED_DrawLine(0,32,0,16,1);
		//OLED_DrawLine(64,32,2,16,1);//?
		//APP_Printf_func("\r\nOLED_Task is running!\r\n",pvParameters,0,NULL);  
		printf("oled task\r\n");
		vTaskDelay(1000);
	 }	 
 }

