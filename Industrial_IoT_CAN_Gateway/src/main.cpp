#include <Arduino.h>
#include "board_config.h"
#include "data_types.h"

// FreeRTOS Queue Handler
QueueHandle_t telemetryQueue;

// Task 1: Rendszer diagnosztika és heartbeat LED
void vTaskSystemMonitor(void *pvParameters) {
    pinMode(STATUS_LED_PIN, OUTPUT);
    
    for (;;) {
        digitalWrite(STATUS_LED_PIN, !digitalRead(STATUS_LED_PIN)); // Toggle LED
        
        // Memória és Task állapot logolása
        Serial.printf("[SYS] Free Heap: %d bytes | Uptime: %lu ms\n", 
                      ESP.getFreeHeap(), millis());
        
        vTaskDelay(pdMS_TO_TICKS(2000)); // 2 sec periódus
    }
}

// Task 2: CAN Bus Reader Task (Skeletal)
void vTaskCANReader(void *pvParameters) {
    TelemetryData_t txData;
    
    for (;;) {
        // Később itt olvassuk a valós CAN üzeneteket
        txData.can_id = 0x12F;
        txData.rpm = 2400;
        txData.temperature = 42.5f;
        txData.system_status = 0x00;
        txData.timestamp = millis();

        // Adat küldése a Queue-ba (Non-blocking / 10ms timeout)
        if (xQueueSend(telemetryQueue, &txData, pdMS_TO_TICKS(10)) != pdPASS) {
            Serial.println("[CAN] ERROR: Queue Full!");
        }

        vTaskDelay(pdMS_TO_TICKS(500)); // 500ms mintavételezés
    }
}

void setup() {
    Serial.begin(DEBUG_BAUD_RATE);
    while (!Serial && millis() < 2000);

    Serial.println("\n=== Industrial IoT & CAN Gateway Initializing ===");

    // 1. Queue létrehozása (max 10 elem fér bele)
    telemetryQueue = xQueueCreate(10, sizeof(TelemetryData_t));

    if (telemetryQueue == NULL) {
        Serial.println("[CRITICAL] Failed to create FreeRTOS Queue!");
        while (1); // Halt
    }

    // 2. FreeRTOS Taskok indítása (Core 0 és Core 1 elosztással)
    // C6 esetén mindkét taskot a 0-s magra tűzzük (vagy sima xTaskCreate-et használunk)
    xTaskCreatePinnedToCore(
        vTaskSystemMonitor, "SysMonitor", 2048, NULL, 1, NULL, 0
    );
    
    xTaskCreatePinnedToCore(
        vTaskCANReader, "CANReader", 4096, NULL, 2, NULL, 0
    );

    Serial.println("[SYS] FreeRTOS Tasks & Queues Started Successfully.");
}

void loop() {
    // Az Arduino loop-ot üresen hagyjuk, mert a FreeRTOS Scheduler vezérel mindent!
    vTaskDelete(NULL); 
}