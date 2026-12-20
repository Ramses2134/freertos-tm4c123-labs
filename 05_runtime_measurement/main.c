/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

/* MCAL includes. */
#include "uart0.h"
#include "GPTM.h"

#define LOAD1_TASK_EXECUTION_TIME             (50U)
#define LOAD2_TASK_EXECUTION_TIME             (10U)

#define NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND 369

void Delay_MS(unsigned long long n)
{
    volatile unsigned long long count = 0;
    while(count++ < (NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND * n) );
}

/* The HW setup function */
static void prvSetupHardware( void );

/* FreeRTOS tasks */
void vRunTimeMeasurementsTask(void *pvParameters);
void vLoad1Task(void *pvParameters);
void vLoad2Task(void *pvParameters);

uint32 ullTasksOutTime[4];
uint32 ullTasksInTime[4];
uint32 ullTasksExecutionTime[4];

/* Used to hold the handle of tasks */
TaskHandle_t xTask1Handle;
TaskHandle_t xTask2Handle;
TaskHandle_t xTask3Handle;

int main()
{
    /* Setup the hardware for use with the Tiva C board. */
    prvSetupHardware();

    /* Create Tasks here */
    xTaskCreate(vRunTimeMeasurementsTask, "Run time", 256, NULL, 1, &xTask1Handle);
    xTaskCreate(vLoad1Task, "Load 1", 256, NULL, 2, &xTask2Handle);
    xTaskCreate(vLoad2Task, "Load 2", 256, NULL, 3, &xTask3Handle);

    vTaskSetApplicationTaskTag( xTask1Handle, ( TaskHookFunction_t ) 1 );
    vTaskSetApplicationTaskTag( xTask2Handle, ( TaskHookFunction_t ) 2 );
    vTaskSetApplicationTaskTag( xTask3Handle, ( TaskHookFunction_t ) 3 );

    /* Now all the tasks have been started - start the scheduler.

    NOTE : Tasks run in system mode and the scheduler runs in Supervisor mode.
    The processor MUST be in supervisor mode when vTaskStartScheduler is
    called.  The demo applications included in the FreeRTOS.org download switch
    to supervisor mode prior to main being called.  If you are not using one of
    these demo application projects then ensure Supervisor mode is used here. */
    vTaskStartScheduler();

    /* Should never reach here!  If you do then there was not enough heap
    available for the idle task to be created. */
    for (;;);

}


static void prvSetupHardware( void )
{
    /* Place here any needed HW initialization such as GPIO, UART, etc.  */
    UART0_Init();
    GPTM_WTimer0Init();
}

void vRunTimeMeasurementsTask(void *pvParameters)
{
    UART0_SendString("Load1Task execution time is ");
    UART0_SendInteger(ullTasksExecutionTime[2] / 10);
    UART0_SendString(" msec \r\n");

    UART0_SendString("Load2Task execution time is ");
    UART0_SendInteger(ullTasksExecutionTime[3] / 10);
    UART0_SendString(" msec \r\n");

    vTaskDelete(NULL);
}

void vLoad1Task(void *pvParameters)
{
    Delay_MS(LOAD1_TASK_EXECUTION_TIME);

    vTaskDelete(NULL);
}

void vLoad2Task(void *pvParameters)
{
    Delay_MS(LOAD2_TASK_EXECUTION_TIME);

    vTaskDelete(NULL);
}

/*-----------------------------------------------------------*/
