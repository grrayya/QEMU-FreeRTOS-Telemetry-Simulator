#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include <stdio.h>

extern void prvSetupHardware(void);

QueueHandle_t telemetry_q;
SemaphoreHandle_t uart_lock;

struct tire_data {
    uint8_t fl_temp;
    uint8_t stint_laps;
};

void read_sensors(void *pvParameters) {
    struct tire_data current_read = {85, 0}; 
    
    for(;;) {
        current_read.fl_temp += 2;
        
        // simulate a pit stop when the softs fall off the cliff
        if (current_read.fl_temp > 110) {
            current_read.fl_temp = 85; 
            current_read.stint_laps = 0; 
        } else {
            current_read.stint_laps++;
        }
        
        xQueueSend(telemetry_q, &current_read, 0);
        vTaskDelay(pdMS_TO_TICKS(500)); 
    }
}

void process_telemetry(void *pvParameters) {
    struct tire_data incoming;
    
    for(;;) {
        if(xQueueReceive(telemetry_q, &incoming, portMAX_DELAY) == pdTRUE) {
            xSemaphoreTake(uart_lock, portMAX_DELAY);
            printf("L%d - FL Tire: %dC\n", incoming.stint_laps, incoming.fl_temp);
            xSemaphoreGive(uart_lock);
        }
    }
}

int main(void) {
    prvSetupHardware();

    telemetry_q = xQueueCreate(10, sizeof(struct tire_data));
    uart_lock = xSemaphoreCreateMutex();

    // bare minimum check before handing off to the scheduler
    if (telemetry_q != NULL && uart_lock != NULL) {
        xTaskCreate(read_sensors, "SensorRead", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
        xTaskCreate(process_telemetry, "TelemProc", configMINIMAL_STACK_SIZE, NULL, 2, NULL);
        vTaskStartScheduler();
    }
    
    for(;;);
    return 0;
}

void vApplicationMallocFailedHook(void) { for(;;); }
void vApplicationIdleHook(void) {}
void vApplicationStackOverflowHook(TaskHandle_t pxTask, char *pcTaskName) { for(;;); }
void vApplicationTickHook(void) {}
