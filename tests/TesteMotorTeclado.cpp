#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "ServoController.h"
#include "BrailleTranslator.h"
#include "teclado.h"

ServoController servos(I2C_NUM_0, 0x40);

// Converte para maiúscula
char normalizar(char c) {
    if (c >= 'a' && c <= 'z') return c - 32;
    return c;
}

extern "C" void app_main(void) {

    // Inicializa
    servos.begin(GPIO_NUM_8, GPIO_NUM_9);
    teclado_init();

    printf("Teste TECLADO + MOTOR iniciado\n");

    while (true) {

        // Espera tecla
        char tecla = teclado_get_char();

        // ignora enter
        if (tecla == '\n' || tecla == '\r') continue;

        tecla = normalizar(tecla);

        // ESC limpa tudo
        if (tecla == 27) {
            exibirCaractereBraille(servos, ' ');
            continue;
        }

        // Mostra no braille
        exibirCaractereBraille(servos, tecla);
    }
}