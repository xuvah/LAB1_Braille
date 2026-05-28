#ifndef TECLADO_H
#define TECLADO_H

// O "escudo mágico" para o C++ ler o código em C
#ifdef __cplusplus
extern "C" {
#endif

// Suas funções declaradas aqui dentro!
void teclado_init();
char teclado_get_char();

// Fim do escudo
#ifdef __cplusplus
}
#endif

#endif // TECLADO_H