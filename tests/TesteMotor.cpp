#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "ServoController.h"
#include "BrailleTranslator.h" // Inclui o novo tradutor

static const char *TAG_MAIN = "MAIN_BRAILLE";
#define BOTAO_BOOT GPIO_NUM_0

// Inicializa a biblioteca na Porta 0, endereço 0x40
ServoController servos(I2C_NUM_0, 0x40);

void inicializar_botao_boot() {
    gpio_reset_pin(BOTAO_BOOT);
    gpio_set_direction(BOTAO_BOOT, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BOTAO_BOOT, GPIO_PULLUP_ONLY);
}

void aguardar_clique_botao() {
    ESP_LOGW(TAG_MAIN, "Aperte BOOT para a próxima letra...");
    while (gpio_get_level(BOTAO_BOOT) == 1) { vTaskDelay(pdMS_TO_TICKS(20)); }
    vTaskDelay(pdMS_TO_TICKS(50));
    while (gpio_get_level(BOTAO_BOOT) == 0) { vTaskDelay(pdMS_TO_TICKS(20)); }
    vTaskDelay(pdMS_TO_TICKS(100));
}

extern "C" void app_main(void) {
    inicializar_botao_boot();

    // Inicializa os pinos I2C (SDA=8, SCL=9)
    if (!servos.begin(GPIO_NUM_8, GPIO_NUM_9)) {
        ESP_LOGE(TAG_MAIN, "Erro ao iniciar motores.");
        return;
    }
    ESP_LOGI(TAG_MAIN, "Sistema pronto para testes em Braille!");
    aguardar_clique_botao();

    while (true) {
        // Testando a sequência da palavra "UFMG" (ou qualquer outra de teste)
        
        ESP_LOGI(TAG_MAIN, "=== Exibindo caractere: 'U' ===");
        exibirCaractereBraille(servos, 'U'); 
        aguardar_clique_botao();

        ESP_LOGI(TAG_MAIN, "=== Exibindo caractere: 'F' ===");
        exibirCaractereBraille(servos, 'F');
        aguardar_clique_botao();

        ESP_LOGI(TAG_MAIN, "=== Exibindo caractere: 'M' ===");
        exibirCaractereBraille(servos, 'M');
        aguardar_clique_botao();

        ESP_LOGI(TAG_MAIN, "=== Exibindo caractere: 'G' ===");
        exibirCaractereBraille(servos, 'G');
        aguardar_clique_botao();

        ESP_LOGI(TAG_MAIN, "=== Exibindo caractere: 'Q' ===");
        exibirCaractereBraille(servos, 'Q');
        aguardar_clique_botao();

        // Testando o comando sem nada / espaço para limpar tudo
        ESP_LOGI(TAG_MAIN, "=== Limpando display (Espaço em branco) ===");
        exibirCaractereBraille(servos, ' '); 
        aguardar_clique_botao();
    }
}