#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <stdint.h>
#include "driver/i2c.h"

class ServoController {
public:
    /**
     * @brief Construtor da classe de controle dos servos.
     * @param port Porta I2C do ESP32-S3 (padrão: I2C_NUM_0)
     * @param address Endereço I2C do PCA9685 (padrão: 0x40)
     */
    ServoController(i2c_port_t port = I2C_NUM_0, uint8_t address = 0x40);

    /**
     * @brief Inicializa o barramento I2C e configura o PCA9685 para 50Hz.
     * @param sda_pin Pino SDA
     * @param scl_pin Pino SCL
     * @return true se inicializado com sucesso, false caso contrário.
     */
    bool begin(gpio_num_t sda_pin, gpio_num_t scl_pin);

    /**
     * @brief Aciona um servo individualmente (gira para a posição máxima).
     * @param servo_num Número do servo no PCA9685 (0 a 5)
     */
    void actuate(uint8_t servo_num);

    /**
     * @brief Desaciona um servo individualmente (volta para a posição inicial).
     * @param servo_num Número do servo no PCA9685 (0 a 5)
     */
    void deactuate(uint8_t servo_num);

    /**
     * @brief Aciona todos os 6 servos simultaneamente.
     */
    void actuateAll();

    /**
     * @brief Desaciona todos os 6 servos simultaneamente.
     */
    void deactuateAll();

    /**
     * @brief Controla os 6 servos de uma vez usando uma máscara de bits.
     * @param bitmask Cada bit representa um servo. 1 = Acionado, 0 = Desacionado.
     * Exemplo: 0b00000011 (aciona os servos 0 e 1, desaciona os outros 4).
     */
    void setStates(uint8_t bitmask);

private:
    i2c_port_t _port;
    uint8_t _address;

    // Funções internas para comunicação I2C com o PCA9685
    void writeRegister(uint8_t reg, uint8_t value);
    uint8_t readRegister(uint8_t reg);
    void setPWMFreq(float freq);
    void setPWM(uint8_t num, uint16_t on, uint16_t off);
};

#endif // SERVO_CONTROLLER_H