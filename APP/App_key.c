#include "App_key.h"
#include "delay.h"
#include "key.h"
#include "App_uart.h"
#include "led.h"

 /* Task to be created. */
void App_Key_Task(void *pvParameters)
{
    /* The parameter value is expected to be 1 as 1 is passed in the
       pvParameters value in the call to xTaskCreate() below. */

    // configASSERT( ( ( uint32_t ) pvParameters ) == 1 );
    u8 key;
    while (1)
    {
        key = KEY_Scan(1);
        LED1 = !LED1;
        if(key == KEY0_PRES)
        {
            printf("KEY0 Pressed!\r\n");
        }
        else if(key == KEY1_PRES)
        {
            printf("KEY1 Pressed!\r\n");
        }
        else if(key == WKUP_PRES)
        {
            printf("WK_UP Pressed!\r\n");
        }
        printf("gogokey\r\n");
        vTaskDelay(1000);
    }
}

