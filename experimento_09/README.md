# Experimento 9 – Sincronização em FreeRTOS (Semáforo Binário e Mutex)

- **Origem no Google Drive:** [Experimento 9](https://drive.google.com/drive/folders/1bgiuxRYji4aCCnGHl3GfF147cjTaWGea)
- **Plataforma:** ESP32 DevKit V1 (Arduino framework + FreeRTOS, Monitor Serial em `115200` baud)

## Montagem

![Montagem](montagem/Montagem_ESP32_LEDs.png)

| ESP32 | Ligação |
|---|---|
| `GPIO 2 (D2)` | resistor de `220 Ω` → ânodo `(+)` do LED 1 (vermelho) |
| `GPIO 4 (D4)` | resistor de `220 Ω` → ânodo `(+)` do LED 2 (verde) |
| `GND` | cátodos `(-)` dos dois LEDs (GND comum) |

## Estrutura

| Pasta | Código | Configuração / Comportamento observado | Vídeo (Drive) |
|---|---|---|---|
| `00_Exemplo_Mutex` | [`00_Exemplo_Mutex.ino`](./00_Exemplo_Mutex/00_Exemplo_Mutex.ino) | Exemplo base com `xSemaphoreCreateMutex()`, 2 tarefas (`xTaskCreate`, `portMAX_DELAY`), `1000 ms` ligado / `500 ms` fora | [20261127_120450.mp4](https://drive.google.com/file/d/1Bb8WaiXdbxFoVzBFVjNv9tq-g3S4KkWN/view) |
| `01_Sem_protecao` | [`01_Sem_protecao.ino`](./01_Sem_protecao/01_Sem_protecao.ino) | Contador compartilhado (`N = 100000` por core, cores 0 e 1, `Esperado: 200000`) **sem** proteção na seção crítica (`delayMicroseconds(10)` expõe condição de corrida) | [20261127_120946.mp4](https://drive.google.com/file/d/1KCpGM2HxXrisOpnp0OfAss2P3j354AG-/view) |
| `02_Semaforo_binario` | [`02_Semaforo_binario.ino`](./02_Semaforo_binario/02_Semaforo_binario.ino) | Mesmo contador (`N = 100000` por core), protegido com `xSemaphoreCreateBinary()` + `xSemaphoreGive()` inicial | [20261127_121230.mp4](https://drive.google.com/file/d/1HUMri-2wDPJ--NVog6muuRuXIxyi31tf/view) |
| `03_Mutex` | [`03_Mutex.ino`](./03_Mutex/03_Mutex.ino) | Mesmo contador (`N = 100000` por core), protegido com `xSemaphoreCreateMutex()` | [20261127_121850.mp4](https://drive.google.com/file/d/10nvszq3A5zv5UMZa7q0qiaPTLvAQmJN5/view) |
| `04_1_Espera_limitada` | [`04_1_Espera_limitada.ino`](./04_1_Espera_limitada/04_1_Espera_limitada.ino) | `HOLD_MS = 1500` e timeout `pdMS_TO_TICKS(1000)` no `xSemaphoreTake`; registra espera ou timeout via `esp_timer_get_time()` | [4.1.mp4](https://drive.google.com/file/d/1W8h-QKBCilLthUCHF1n485g1h904fdO2/view) |
| `04_2_Mutex_nao_liberado` | [`04_2_Mutex_nao_liberado.ino`](./04_2_Mutex_nao_liberado/04_2_Mutex_nao_liberado.ino) | `HOLD_MS = 1000`, `portMAX_DELAY`; `GPIO 2` entra em loop infinito sem `xSemaphoreGive(mutex)`, bloqueando `GPIO 4` | [4.2.mp4](https://drive.google.com/file/d/1Iyk9eRzlDDtZEOp6vu6G1iGGEPfcO7yI/view) |
| `04_3_A_100ms` | [`04_3_A_100ms.ino`](./04_3_A_100ms/04_3_A_100ms.ino) | `HOLD_MS = 100`, `portMAX_DELAY`, alternância entre `GPIO 2` (core 0) e `GPIO 4` (core 1) | [4.3A.mp4](https://drive.google.com/file/d/1-QX61vEZPOtyBCnvI5lDXsD6Tm40AkHw/view) |
| `04_3_B_1000ms` | [`04_3_B_1000ms.ino`](./04_3_B_1000ms/04_3_B_1000ms.ino) | `HOLD_MS = 1000`, `portMAX_DELAY`, alternância entre `GPIO 2` e `GPIO 4` | [4.3B.mp4](https://drive.google.com/file/d/1e4tjppGkaWxozVjHwgl6mqD-wSdy1maF/view) |
| `04_3_C_3000ms` | [`04_3_C_3000ms.ino`](./04_3_C_3000ms/04_3_C_3000ms.ino) | `HOLD_MS = 3000`, `portMAX_DELAY`, alternância entre `GPIO 2` e `GPIO 4` | [4.3C.mp4](https://drive.google.com/file/d/1ZvTfxLn1CpNA7MvLEqECgUOvJ0nwR2KN/view) |
