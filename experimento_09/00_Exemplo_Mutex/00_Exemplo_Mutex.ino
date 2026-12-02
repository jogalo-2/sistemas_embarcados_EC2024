#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

// Definição dos pinos dos LEDs
#define LED1_PIN 2
#define LED2_PIN 4

// Identificador do Mutex
SemaphoreHandle_t xMutex;

// Tarefa responsável pelo LED 1
void tarefaLED1(void *pvParameters) {

  for (;;) {

    // Solicita acesso ao recurso compartilhado
    if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {

      Serial.println("Tarefa 1 obteve o Mutex!");

      // Indica que a Tarefa 1 está na região crítica
      digitalWrite(LED1_PIN, HIGH);

      // Simula uma operação utilizando o recurso
      vTaskDelay(pdMS_TO_TICKS(1000));

      digitalWrite(LED1_PIN, LOW);

      Serial.println("Tarefa 1 liberou o Mutex!");

      // Libera o Mutex
      xSemaphoreGive(xMutex);
    }

    // Aguarda antes de solicitar novamente
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// Tarefa responsável pelo LED 2
void tarefaLED2(void *pvParameters) {

  for (;;) {

    // Solicita acesso ao recurso compartilhado
    if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {

      Serial.println("Tarefa 2 obteve o Mutex!");

      // Indica que a Tarefa 2 está na região crítica
      digitalWrite(LED2_PIN, HIGH);

      // Simula uma operação utilizando o recurso
      vTaskDelay(pdMS_TO_TICKS(1000));

      digitalWrite(LED2_PIN, LOW);

      Serial.println("Tarefa 2 liberou o Mutex!");

      // Libera o Mutex
      xSemaphoreGive(xMutex);
    }

    // Aguarda antes de solicitar novamente
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {

  Serial.begin(115200);

  // Configuração dos LEDs
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);

  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);

  // Criação do Mutex
  xMutex = xSemaphoreCreateMutex();

  if (xMutex == NULL) {
    Serial.println("Erro ao criar o Mutex!");
    return;
  }

  Serial.println("Mutex criado com sucesso!");

  // Criação das tarefas
  xTaskCreate(
    tarefaLED1,
    "Tarefa LED 1",
    2048,
    NULL,
    1,
    NULL
  );

  xTaskCreate(
    tarefaLED2,
    "Tarefa LED 2",
    2048,
    NULL,
    1,
    NULL
  );
}

void loop() {
  // As tarefas são executadas pelo FreeRTOS
}

