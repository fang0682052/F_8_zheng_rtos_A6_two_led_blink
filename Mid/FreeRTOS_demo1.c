#include "FreeRTOS_demo1.h"



typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
    TickType_t delay;
} LED_Config_t;

LED_Config_t led1_config = {LED1_GPIO_Port, LED1_Pin, 300};
LED_Config_t led2_config = {LED2_GPIO_Port, LED2_Pin, 800};


void LED_Task(void * arg)
{
    LED_Config_t *config = (LED_Config_t *)arg;
    while(1)
    {
        Int_LED_Toggle(config->port, config->pin);
        vTaskDelay(pdMS_TO_TICKS(config->delay));
    }
}



void FreeRTOS_Start(void)
{
    xTaskCreate(LED_Task, "LED1", 512, &led1_config, 2, NULL);
    xTaskCreate(LED_Task, "LED2", 512, &led2_config, 2, NULL);

    vTaskStartScheduler();
}