# Componente: ServoController (PCA9685)

Esta biblioteca foi desenvolvida para o ESP32-S3 (via ESP-IDF) para controlar um conjunto de até 6 micro servos SG90 conectados a um módulo PCA9685. 

O foco da biblioteca é **abstrair ângulos e frequências**. O usuário final apenas lida com a lógica de negócio do projeto: **Acionar** (posição máxima) ou **Desacionar** (retorno à posição inicial).

## Características
- **Inicialização limpa:** Por padrão, todos os motores são forçados para o estado "Desacionado" ao iniciar o controlador.
- **Controle Direto:** Métodos simples de acionamento de um único motor.
- **Controle em Lote:** Capacidade de enviar configurações simultâneas para vários motores usando mapeamento de bits (bitmask).

## Como Instanciar e Inicializar

Inclua o cabeçalho e crie o objeto, depois chame o método `begin()` informando os pinos do barramento I2C que estão conectados no seu ESP32-S3.

```cpp
#include "ServoController.h"

// Define a porta I2C e o endereço padrão (0x40)
ServoController servos(I2C_NUM_0, 0x40);

void app_main(void) {
    // Configura os pinos I2C (exemplo: SDA = GPIO 8, SCL = GPIO 9 no DevKit S3)
    if (servos.begin(GPIO_NUM_8, GPIO_NUM_9)) {
        printf("PCA9685 inicializado e motores em posição zero.\n");
    }
}

CONTROLES:

Professor:
- Digitar letra + ENTER

Aluno:
- Digitar letra + ESPAÇO

ESC:
- Reiniciar jogo

Fluxo:
1. Professor escolhe letra
2. Sistema mostra no Braille
3. Aluno tenta acertar
4. Sistema responde com áudio