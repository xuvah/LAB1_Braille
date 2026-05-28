#ifndef BRAILLE_TRANSLATOR_H
#define BRAILLE_TRANSLATOR_H

#include "ServoController.h"

/**
 * @brief Traduz um caractere para o padrão Braille 2x3 e aciona os servos sincronizadamente.
 * @param controller Referência para a instância do ServoController.
 * @param caractere A letra a ser exibida ('a' até 'z', 'A' até 'Z'). Espaço ' ' limpa todos.
 */
void exibirCaractereBraille(ServoController &controller, char caractere);

#endif // BRAILLE_TRANSLATOR_H