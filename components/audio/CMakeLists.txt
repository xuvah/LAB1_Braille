idf_component_register(
    SRCS "audio.cpp"
    INCLUDE_DIRS "include"
    REQUIRES esp_driver_uart  esp_driver_gpio # Avisa que vamos usar a Serial Nativa!
)