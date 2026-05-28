#include "teclado.h"

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#include "usb/usb_host.h"
#include "usb/hid_host.h"
#include "usb/hid_usage_keyboard.h"

// -------- FILA --------
static QueueHandle_t fila_teclas;

// -------- TABELA (ORIGINAL SUA) --------
extern const uint8_t keycode2ascii[57][2];

// -------- CONVERSÃO --------
static char converter(uint8_t modifier, uint8_t keycode) {

    if (keycode >= 57) return 0;

    int shift = (modifier & (HID_LEFT_SHIFT | HID_RIGHT_SHIFT)) ? 1 : 0;

    return keycode2ascii[keycode][shift];
}

// -------- PROCESSA TECLA --------
static void processar_teclas(const uint8_t *data) {

    hid_keyboard_input_report_boot_t *kb =
        (hid_keyboard_input_report_boot_t *)data;

    for (int i = 0; i < 6; i++) {

        uint8_t keycode = kb->key[i];
        if (keycode == 0) continue;

        char c = converter(kb->modifier.val, keycode);

        if (c != 0) {
            xQueueSend(fila_teclas, &c, 0);
        }
    }
}

// -------- CALLBACK --------
void hid_host_interface_callback(hid_host_device_handle_t dev,
                                 hid_host_interface_event_t event,
                                 void *arg) {

    if (event != HID_HOST_INTERFACE_EVENT_INPUT_REPORT) return;

    uint8_t data[64];
    size_t len;

    hid_host_device_get_raw_input_report_data(dev, data, 64, &len);

    processar_teclas(data);
}

// -------- DEVICE --------
void hid_host_device_callback(hid_host_device_handle_t dev,
                              hid_host_driver_event_t event,
                              void *arg) {
    // mantém compatível com original (sem lógica extra)
}

// -------- INIT --------
void teclado_init() {

    fila_teclas = xQueueCreate(10, sizeof(char));

    usb_host_config_t host = {
        .skip_phy_setup = false,
        .intr_flags = ESP_INTR_FLAG_LEVEL1,
    };

    usb_host_install(&host);

    hid_host_driver_config_t hid = {
        .create_background_task = true,
        .task_priority = 5,
        .stack_size = 4096,
        .core_id = tskNO_AFFINITY,
        .callback = hid_host_device_callback
    };

    hid_host_install(&hid);
}

// -------- GET CHAR --------
char teclado_get_char() {

    char c;

    if (xQueueReceive(fila_teclas, &c, portMAX_DELAY)) {
        return c;
    }

    return 0;
}