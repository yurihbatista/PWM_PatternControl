# PWM_PatternControl

Controlador de padrões PWM determinístico para **ESP32-S3** desenvolvido em **C e C++** sobre o framework **ESP-IDF** e **FreeRTOS**. O firmware recebe sequências programáveis de modulação via **MQTT sobre TLS** (`MQTTS`), realiza o *parsing* de comandos JSON e aciona canais de hardware **LEDC** com suporte a saída simples, ponte H unipolar/bipolar e chaveamento AC defasado em 180°.

---

## Arquitetura do Sistema

O firmware utiliza uma arquitetura assimétrica dividida entre os dois núcleos do ESP32-S3 para isolar a latência da pilha de rede da temporização da geração de sinal:

```text
+-----------------------------------+       +----------------------------------------+
|          Core 0 (Protocol)        |       |         Core 1 (Deterministic)         |
|                                   |       |                                        |
|  Wi-Fi STA ─► MQTTS (TLS)         |       |  PWM_Controller::run()                 |
|                 │                 |       |    ├─ Lê estado sob Mutex              |
|                 ▼                 |       |    ├─ Aciona canais LEDC (Posse única) |
|         patternsQueue (xQueue)    |       |    └─ Temporização por passo (ms)      |
|                 │                 |       |              ▲                         |
|                 ▼                 |       |              │ xTaskAbortDelay()       |
|  PWM_Controller::taskLogic()      |       |              │                         |
|    ├─ Parse JSON (cJSON)          |       |    ┌─────────┴──────────┐              |
|    └─ Atualiza estado ────────────┼───────┼───►│   patternMutex     │              |
|       (std::move + Flags)         |       |    │ (xSemaphoreMutex)  │              |
+-----------------------------------+       +----+--------------------+--------------+
