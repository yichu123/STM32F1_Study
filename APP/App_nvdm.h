#ifndef __APP_NVDM_H
#define __APP_NVDM_H	
 
#include "FreeRTOS.h"
#include "semphr.h"
#include "flash.h"

void App_Nvdm_Task(void * pvParameters );

extern TaskHandle_t Nvdm_Task_xHandle;

#endif
