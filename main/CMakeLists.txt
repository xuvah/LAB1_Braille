idf_component_register(
    SRCS "main.cpp"
    INCLUDE_DIRS "."
    REQUIRES servocontroller braille audio teclado espressif__usb espressif__usb_host_hid esp_driver_gpio
)