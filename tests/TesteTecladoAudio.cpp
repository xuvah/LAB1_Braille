#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "audio.h"
#include "teclado.h"

// Converte para maiúscula
char normalizar(char c) {
    if (c >= 'a' && c <= 'z') return c - 32;
    return c;
}

extern "C" void app_main(void) {

    // Inicializa áudio e teclado
    audio_init();
    teclado_init();

    printf("Teste TECLADO + AUDIO iniciado\n");

    while (true) {

        char tecla = teclado_get_char();

        if (tecla == '\n' || tecla == '\r') continue;

        tecla = normalizar(tecla);

        // ESC → toca erro
        if (tecla == 27) {
            trata_comando(2, 0);
            continue;
        }

        // toca letra
        trata_comando(3, tecla);

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}