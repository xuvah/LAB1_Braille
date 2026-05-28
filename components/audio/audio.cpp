#include "audio.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include <stdio.h>

// ---------------- HARDWARE (UART NATIVA ESP-IDF) ----------------
#define UART_NUM UART_NUM_2
#define TXD_PIN (GPIO_NUM_17) // Pino TX
#define RXD_PIN (GPIO_NUM_16) // Pino RX

// ---------------- DICIONÁRIO ----------------
typedef struct {
    char letra;
    int musica;
} Item;

Item dicionario[] = {
    {'A', 1},{'B', 2},{'C', 3},{'D', 4},{'E', 5},
    {'F', 6},{'G', 7},{'H', 8},{'I', 9},{'J', 10},
    {'K', 11},{'L', 12},{'M', 13},{'N', 14},{'O', 15},
    {'P', 16},{'Q', 17},{'R', 18},{'S', 19},{'T', 20},
    {'U', 21},{'V', 22},{'W', 23},{'X', 24},{'Y', 25},{'Z', 26}
};

// ---------------- FUNÇÃO P/ ENVIAR COMANDOS AO DFPLAYER ----------------
void envia_comando_dfplayer(uint8_t comando, uint8_t param1, uint8_t param2) {
    // O protocolo do DFPlayer exige 10 bytes exatos
    uint8_t buffer[10] = {0x7E, 0xFF, 0x06, comando, 0x00, param1, param2, 0x00, 0x00, 0xEF};
    
    // Calcula o Checksum de segurança
    uint16_t checksum = 0 - (buffer[1] + buffer[2] + buffer[3] + buffer[4] + buffer[5] + buffer[6]);
    buffer[7] = (uint8_t)(checksum >> 8);
    buffer[8] = (uint8_t)(checksum & 0xFF);
    
    // Envia pela porta Serial
    uart_write_bytes(UART_NUM, (const char *)buffer, 10);
}

// ---------------- BUSCA ----------------
int buscarMusica(char letra) {
    if (letra >= 'a' && letra <= 'z') {
        letra = letra - 'a' + 'A';
    }
    int tamanho = sizeof(dicionario) / sizeof(dicionario[0]);
    for (int i = 0; i < tamanho; i++) {
        if (dicionario[i].letra == letra) {
            return dicionario[i].musica;
        }
    }
    return -1;
}

// ---------------- INIT -----------------
void audio_init() {
    printf("Iniciando DFPlayer...\n");

    // Configura a porta Serial (UART) do jeito que o compilador C++ gosta
    uart_config_t uart_config = {}; // Cria a estrutura zerada
    uart_config.baud_rate = 9600;
    uart_config.data_bits = UART_DATA_8_BITS;
    uart_config.parity    = UART_PARITY_DISABLE;
    uart_config.stop_bits = UART_STOP_BITS_1;
    uart_config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
    uart_config.source_clk = UART_SCLK_DEFAULT;
    
    uart_driver_install(UART_NUM, 128 * 2, 0, 0, NULL, 0);
    uart_param_config(UART_NUM, &uart_config);
    uart_set_pin(UART_NUM, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    // Espera o módulo ligar e define o Volume (comando 0x06) para 30
    envia_comando_dfplayer(0x06, 0x00, 30);
    printf("Audio pronto!\n");
}
// ---------------- COMANDOS ----------------
void trata_comando(int comando, char letra) {
    
    uint16_t track = 0;

    // ACERTO
    if (comando == 1) {
        printf("Audio: ACERTO\n");
        track = 27;
    }
    // ERRO
    else if (comando == 2) {
        printf("Audio: ERRO\n");
        track = 28;
    }
    // LETRA
    else {
        int musica = buscarMusica(letra);
        if (musica != -1) {
            printf("Audio: letra %c\n", letra);
            track = musica;
        } else {
            printf("Letra invalida\n");
        }
    }

    // Se achou uma track, toca a pasta MP3 (comando 0x12 do DFPlayer)
    if (track != 0) {
        envia_comando_dfplayer(0x12, (track >> 8) & 0xFF, track & 0xFF);
    }
}