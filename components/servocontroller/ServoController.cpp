#include "ServoController.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <math.h>

// Endereços de registradores do PCA9685
#define PCA9685_MODE1      0x00
#define PCA9685_PRESCALE   0xFE
#define PCA9685_LED0_ON_L  0x06

// Configurações mecânicas do SG90 (Ajuste fino caso necessário)
// Frequência = 50Hz (20ms por ciclo). Resolução = 4096.
// 1.0ms (Inicial) = (1/20) * 4096 = ~205 ticks
// 2.0ms (Máximo) = (2/20) * 4096 = ~410 ticks
const uint16_t TICK_MIN = 205; 
const uint16_t TICK_MAX = 410; 

ServoController::ServoController(i2c_port_t port, uint8_t address) 
    : _port(port), _address(address) {}

bool ServoController::begin(gpio_num_t sda_pin, gpio_num_t scl_pin) {
    i2c_config_t conf = {};
    conf.mode = I2C_MODE_MASTER;
    conf.sda_io_num = sda_pin;
    conf.scl_io_num = scl_pin;
    conf.sda_pullup_en = GPIO_PULLUP_ENABLE;
    conf.scl_pullup_en = GPIO_PULLUP_ENABLE;
    conf.master.clk_speed = 100000; // 100 kHz para compatibilidade segura

    // Configura e instala o driver I2C
    i2c_param_config(_port, &conf);
    esp_err_t err = i2c_driver_install(_port, conf.mode, 0, 0, 0);
    if (err != ESP_OK) return false;

    // Reseta o chip PCA9685
    writeRegister(PCA9685_MODE1, 0x00);
    vTaskDelay(pdMS_TO_TICKS(10));

    // Configura a frequência padrão para os servos SG90 (50 Hz)
    setPWMFreq(50.0);

    // Garante que o estado inicial de todos seja "Desacionado"
    deactuateAll();

    return true;
}

void ServoController::actuate(uint8_t servo_num) {
    if (servo_num > 5) return; // Proteção para controlar apenas até 6 motores (0-5)
    setPWM(servo_num, 0, TICK_MAX);
}

void ServoController::deactuate(uint8_t servo_num) {
    if (servo_num > 5) return;
    setPWM(servo_num, 0, TICK_MIN);
}

void ServoController::actuateAll() {
    for (uint8_t i = 0; i < 6; i++) {
        actuate(i);
    }
}

void ServoController::deactuateAll() {
    for (uint8_t i = 0; i < 6; i++) {
        deactuate(i);
    }
}

void ServoController::setStates(uint8_t bitmask) {
    // Itera pelos 6 servos (bit 0 ao bit 5)
    for (uint8_t i = 0; i < 6; i++) {
        if (bitmask & (1 << i)) {
            actuate(i); // Bit é 1: Aciona
        } else {
            deactuate(i); // Bit é 0: Desaciona
        }
    }
}

// ---------------- Métodos Internos / Privados ---------------- //

void ServoController::setPWMFreq(float freq) {
    freq *= 0.9; // Ajuste de calibração para o oscilador interno do PCA9685
    float prescaleval = 25000000.0 / 4096.0 / freq - 1.0;
    uint8_t prescale = floor(prescaleval + 0.5);

    uint8_t oldmode = readRegister(PCA9685_MODE1);
    uint8_t newmode = (oldmode & 0x7F) | 0x10; // Modo Sleep para trocar prescaler
    
    writeRegister(PCA9685_MODE1, newmode);
    writeRegister(PCA9685_PRESCALE, prescale);
    writeRegister(PCA9685_MODE1, oldmode);
    
    vTaskDelay(pdMS_TO_TICKS(5));
    writeRegister(PCA9685_MODE1, oldmode | 0xA0); // Auto-incremento ativado
}

void ServoController::setPWM(uint8_t num, uint16_t on, uint16_t off) {
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (_address << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, PCA9685_LED0_ON_L + 4 * num, true);
    i2c_master_write_byte(cmd, on & 0xFF, true);
    i2c_master_write_byte(cmd, on >> 8, true);
    i2c_master_write_byte(cmd, off & 0xFF, true);
    i2c_master_write_byte(cmd, off >> 8, true);
    i2c_master_stop(cmd);
    
    i2c_master_cmd_begin(_port, cmd, pdMS_TO_TICKS(100));
    i2c_cmd_link_delete(cmd);
}

void ServoController::writeRegister(uint8_t reg, uint8_t value) {
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (_address << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, reg, true);
    i2c_master_write_byte(cmd, value, true);
    i2c_master_stop(cmd);
    i2c_master_cmd_begin(_port, cmd, pdMS_TO_TICKS(100));
    i2c_cmd_link_delete(cmd);
}

uint8_t ServoController::readRegister(uint8_t reg) {
    uint8_t data;
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (_address << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(cmd, reg, true);
    i2c_master_start(cmd); // Repeated start
    i2c_master_write_byte(cmd, (_address << 1) | I2C_MASTER_READ, true);
    i2c_master_read_byte(cmd, &data, I2C_MASTER_NACK);
    i2c_master_stop(cmd);
    i2c_master_cmd_begin(_port, cmd, pdMS_TO_TICKS(100));
    i2c_cmd_link_delete(cmd);
    return data;
}