#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

constexpr int LED1 = 2, LED2 = 4;
constexpr int N = 100000;
volatile uint32_t contador = 0;
SemaphoreHandle_t protecao, concluidas;
void tarefa(void *arg) {
  int led = (int)(intptr_t)arg;
  digitalWrite(led, HIGH);
  for (int i = 0; i < N; ++i) {
    xSemaphoreTake(protecao, portMAX_DELAY);
    uint32_t valor = contador;
    // Intervalo curto para expor a janela de concorrência.
    delayMicroseconds(10);
    contador = valor + 1;
    xSemaphoreGive(protecao);
    if (i % 1000 == 0) vTaskDelay(1);
  }
  digitalWrite(led, LOW);
  xSemaphoreGive(concluidas);
  vTaskDelete(NULL);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  concluidas = xSemaphoreCreateCounting(2, 0);
  if (!concluidas) abort();
  protecao = xSemaphoreCreateBinary();
  if (!protecao) abort();
  xSemaphoreGive(protecao);
  xTaskCreatePinnedToCore(tarefa, "LED1", 4096, (void*)LED1, 1, NULL, 0);
  xTaskCreatePinnedToCore(tarefa, "LED2", 4096, (void*)LED2, 1, NULL, 1);
  xSemaphoreTake(concluidas, portMAX_DELAY);
  xSemaphoreTake(concluidas, portMAX_DELAY);
  Serial.printf("Esperado: %u | Obtido: %u\n", 2u*N, (unsigned)contador);
}
void loop() { vTaskDelay(pdMS_TO_TICKS(1000)); }
