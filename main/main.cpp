#include <ctype.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "ServoController.h"
#include "BrailleTranslator.h"
#include "audio.h"
#include "teclado.h"

// -------- HARDWARE --------
ServoController servos(I2C_NUM_0, 0x40);

// -------- UTIL --------
char normalizar(char c) {
    if (c >= 'a' && c <= 'z') return c - 32;
    return c;
}

// -------- MAIN --------
extern "C" void app_main(void) {

    // Inicializações
    servos.begin(GPIO_NUM_8, GPIO_NUM_9);
    audio_init();
    teclado_init();

    while (true) {

        char letra_prof = 0;

        // ================= PROFESSOR =================
        while (true) {
            char c = teclado_get_char();

            // ENTER ignorado
            if (c == '\r' || c == '\n') continue;

            letra_prof = normalizar(c);
            break;
        }

        // Mostra braille
        exibirCaractereBraille(servos, letra_prof);

        // ================= ALUNO =================
        while (true) {

            char letra = teclado_get_char();

            // ESC REINICIA
            if (letra == 27) break;

            letra = normalizar(letra);

            // precisa apertar espaço pra confirmar
            char confirm = teclado_get_char();
            if (confirm != ' ') continue;
            
            // áudio da letra
            trata_comando(3, letra);
            vTaskDelay(pdMS_TO_TICKS(3000));

            if (letra == letra_prof) {
                // acerto
                trata_comando(1, 0);
                vTaskDelay(pdMS_TO_TICKS(3000));
                break;
            } else {
                // erro
                trata_comando(2, 0);
                vTaskDelay(pdMS_TO_TICKS(3000));
            }
        }

        // limpa braille
        exibirCaractereBraille(servos, ' ');
    }
}