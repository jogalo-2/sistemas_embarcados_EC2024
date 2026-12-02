#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_timer.h"

SemaphoreHandle_t mutex;
constexpr int HOLD_MS = 1500;

void tarefa(void *arg) {
  int led = (int)(intptr_t)arg;
  for (;;) {
    int64_t inicio = esp_timer_get_time();
    if (xSemaphoreTake(mutex, pdMS_TO_TICKS(1000)) == pdTRUE) {
      Serial.printf("GPIO %d: espera %.3f ms\n", led, (esp_timer_get_time()-inicio)/1000.0);
      digitalWrite(led, HIGH);
      vTaskDelay(pdMS_TO_TICKS(HOLD_MS));
      digitalWrite(led, LOW);
      xSemaphoreGive(mutex);
    } else {
      Serial.printf("GPIO %d: timeout após %.3f ms\n", led, (esp_timer_get_time()-inicio)/1000.0);
    }
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}
void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);
  pinMode(4, OUTPUT);
  mutex = xSemaphoreCreateMutex();
  if (!mutex) abort();
  xTaskCreatePinnedToCore(tarefa, "LED1", 4096, (void*)2, 1, NULL, 0);
  vTaskDelay(pdMS_TO_TICKS(20));
  xTaskCreatePinnedToCore(tarefa, "LED2", 4096, (void*)4, 1, NULL, 1);
}
void loop() { vTaskDelay(pdMS_TO_TICKS(1000)); }
