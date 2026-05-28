#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "ServoController.h"
#include "BrailleTranslator.h"
#include "audio.h"

// -------- HARDWARE --------
ServoController servos(I2C_NUM_0, 0x40);

// -------- DELAY PADRÃO --------
#define TEMPO_AUDIO 3000

// -------- FUNÇÃO DE TESTE --------
void executar_rodada(char letra_prof, const char* tentativas) {

    // Mostra qual é a letra
    printf("\n==== NOVA RODADA ====\n");
    printf("Professor definiu: %c\n", letra_prof);

    // Mostra braille
    exibirCaractereBraille(servos, letra_prof);

    vTaskDelay(pdMS_TO_TICKS(2000));

    // Loop das tentativas
    for (int i = 0; tentativas[i] != '\0'; i++) {

        char tentativa = tentativas[i];

        printf("Aluno tentou: %c\n", tentativa);

        // Toca letra
        trata_comando(3, tentativa);
        vTaskDelay(pdMS_TO_TICKS(TEMPO_AUDIO));

        // Verifica
        if (tentativa == letra_prof) {

            printf("Resultado: ACERTO\n");
            trata_comando(1, 0);
            vTaskDelay(pdMS_TO_TICKS(TEMPO_AUDIO));
            break;

        } else {

            printf("Resultado: ERRO\n");
            trata_comando(2, 0);
            vTaskDelay(pdMS_TO_TICKS(TEMPO_AUDIO));
        }
    }

    // Limpa braille
    exibirCaractereBraille(servos, ' ');
    vTaskDelay(pdMS_TO_TICKS(1000));
}

// -------- MAIN DE TESTE --------
extern "C" void app_main(void) {

    printf("==== TESTE AUTOMATICO DO JOGO ====\n");

    // Init hardware
    servos.begin(GPIO_NUM_8, GPIO_NUM_9);
    audio_init();

    vTaskDelay(pdMS_TO_TICKS(2000));

    // -------- CASOS DE TESTE --------

    // Teste 1: erro → erro → acerto
    executar_rodada('A', "BCA");

    // Teste 2: acerto direto
    executar_rodada('M', "M");

    // Teste 3: múltiplos erros
    executar_rodada('Z', "ABCDEZ");

    // Teste 4: letras variadas
    executar_rodada('F', "XYZF");

    printf("\n==== TESTES FINALIZADOS ====\n");

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}