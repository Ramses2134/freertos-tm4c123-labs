/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* MCAL includes. */
#include "gpio.h"
#include "uart0.h"

/* Other includes */
#include <stdlib.h>

/* The HW setup function */
static void prvSetupHardware( void );

/* Preprocessor Macros */
#define mainRED_LED   0
#define mainGREEN_LED 1
#define mainBLUE_LED  2

/* FreeRTOS tasks */
void vreadButtonTask(void *pvParameters);
void vtoggleLedTask(void *pvParameters);

/* FreeRTOS Binary Semaphores */
xSemaphoreHandle xBinarySemaphore;

/* Synchronization Variable */
uint32_t uiLedToToggle;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create a binary semaphore */
    xBinarySemaphore = xSemaphoreCreateBinary();
    xSemaphoreGive(xBinarySemaphore);
    /* Create Tasks here */
    xTaskCreate(vreadButtonTask, "Producer Task", 256, NULL, 1, NULL);
    xTaskCreate(vtoggleLedTask, "Consumer Task", 256, NULL, 2, NULL);

    vTaskStartScheduler();

    /* Should never reach here!  If you do then there was not enough heap
    available for the idle task to be created. */
    for (;;);

}


static void prvSetupHardware( void )
{
    /* Place here any needed HW initialization such as GPIO, UART, etc.  */
    GPIO_BuiltinButtonsLedsInit();
    UART0_Init();
}

void vPedestrianLightTask(void *pvParameters)
{
    //const TickType_t xDelay = pdMS_TO_TICKS(150);
    for (;;)
    {

        //vTaskDelay(xDelay);
        uint8 ucButtonState = GPIO_SW1GetState();
        if(ucButtonState == PRESSED)
        {
            xSemaphoreGive(xBinarySemaphore);
        }
    }
}

void vTrafficLightTask(void *pvParameters)
{
    for (;;) {
        /* Tries to take the binary semaphore to check if a new data is available for processing. */
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE)
        {
            GPIO_GreenLedToggle() ;
        }
    }
}
/*-----------------------------------------------------------*/
