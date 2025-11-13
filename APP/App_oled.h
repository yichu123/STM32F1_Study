#ifndef __APP_OLED_H
#define __APP_OLED_H	

#include "FreeRTOS.h"
#include "semphr.h"

void App_OLED_Task( void * pvParameters );

extern TaskHandle_t OLED_Task_xHandle;

#endif
 		 				    
