#include "BrailleTranslator.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <ctype.h>

// Mapeamento dos bits considerando a pinagem do PCA9685 (0 a 5):
// Ponto 1 (Sup Esq) -> Bit 0 (1)   | Ponto 4 (Sup Dir) -> Bit 3 (8)
// Ponto 2 (Meio Esq)-> Bit 1 (2)   | Ponto 5 (Meio Dir)-> Bit 4 (16)
// Ponto 3 (Inf Esq) -> Bit 2 (4)   | Ponto 6 (Inf Dir) -> Bit 5 (32)

uint8_t obterBitmaskBraille(char c) {
    c = tolower(c); // Garante que aceita maiúsculas e minúsculas

    switch (c) {
        case 'a': return 0b00000001; // Ponto 1
        case 'b': return 0b00000011; // Pontos 1, 2
        case 'c': return 0b00001001; // Pontos 1, 4
        case 'd': return 0b00011001; // Pontos 1, 4, 5
        case 'e': return 0b00010001; // Pontos 1, 5
        case 'f': return 0b00001011; // Pontos 1, 2, 4
        case 'g': return 0b00011011; // Pontos 1, 2, 4, 5
        case 'h': return 0b00010011; // Pontos 1, 2, 5
        case 'i': return 0b00001010; // Pontos 2, 4
        case 'j': return 0b00011010; // Pontos 2, 4, 5
        case 'k': return 0b00000101; // Pontos 1, 3
        case 'l': return 0b00000111; // Pontos 1, 2, 3
        case 'm': return 0b00001101; // Pontos 1, 3, 4
        case 'n': return 0b00011101; // Pontos 1, 3, 4, 5
        case 'o': return 0b00010101; // Pontos 1, 3, 5
        case 'p': return 0b00001111; // Pontos 1, 2, 3, 4
        case 'q': return 0b00011111; // Pontos 1, 2, 3, 4, 5
        case 'r': return 0b00010111; // Pontos 1, 2, 3, 5
        case 's': return 0b00001110; // Pontos 2, 3, 4
        case 't': return 0b00011110; // Pontos 2, 3, 4, 5
        case 'u': return 0b00100101; // Pontos 1, 3, 6
        case 'v': return 0b00100111; // Pontos 1, 2, 3, 6
        case 'w': return 0b00011010; // Pontos 2, 4, 5, 6 (Exceção da regra do W no Braille)
        case 'x': return 0b00101101; // Pontos 1, 3, 4, 6
        case 'y': return 0b00111101; // Pontos 1, 3, 4, 5, 6
        case 'z': return 0b00110101; // Pontos 1, 3, 5, 6
        case ' ': 
        default:  return 0b00000000; // Espaço ou caractere inválido limpa tudo
    }
}

void exibirCaractereBraille(ServoController &controller, char caractere) {
    // 1. Primeiro abaixa todos os pinos (Desaciona tudo)
    controller.deactuateAll();
    
    // Pequeno delay em milissegundos para os motores completarem o movimento de descida
    // antes de subir os próximos (ajuda no efeito mecânico de transição)
    vTaskDelay(pdMS_TO_TICKS(2000)); 

    // 2. Obtém a máscara da letra desejada
    uint8_t mascara = obterBitmaskBraille(caractere);

    // 3. Ativa junto os motores daquela letra de forma sincronizada
    controller.setStates(mascara);
}