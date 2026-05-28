idf_component_register(
    SRCS "teclado.c"
    INCLUDE_DIRS "include"
    REQUIRES espressif__usb espressif__usb_host_hid esp_driver_gpio
)