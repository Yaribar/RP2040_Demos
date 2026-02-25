# cmake version
cmake_minimum_required(VERSION 3.13)

# include the sdk.cmake file
include(pico_sdk_import.cmake)

# give the project a name (anything you want)
project(Serial_Blink C CXX ASM)

# initialize the sdk
pico_sdk_init()

add_executable(Serial_Blink)

target_sources(Serial_Blink PRIVATE serial_blink.c)

# Pull in our pico_stdlib which pulls in commonly used features
target_link_libraries(Serial_Blink hardware_timer pico_stdlib pico_bootsel_via_double_reset)

# Enable USB serial output (so printf goes over USB)
pico_enable_stdio_usb(Serial_Blink 1)
pico_enable_stdio_uart(Serial_Blink 0)

# create map/bin/hex file etc.
pico_add_extra_outputs(Serial_Blink)
