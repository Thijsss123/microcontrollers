#include <stdio.h>
#include "myPWM.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
//zever

void app_main(void)
{
    myPWM_setup();

    while (1) {
        
        for (int duty = 0; duty <= 8191; duty += 32) {
            myPWM_set_duty(duty);
            vTaskDelay(10 / portTICK_PERIOD_MS); // 10ms delay
            printf("Duty: %d\n", duty);
        }
        
        for (int duty = 8191; duty >= 0; duty -= 32) {
            myPWM_set_duty(duty);
            vTaskDelay(10 / portTICK_PERIOD_MS); // 10ms delay
            printf("Duty: %d\n", duty);
        }
    }
}
