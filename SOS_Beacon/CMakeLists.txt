# cmake version
cmake_minimum_required(VERSION 3.13)

# include the sdk.cmake file
include(pico_sdk_import.cmake)

# give the project a name (anything you want)
project(SOS_Beacon C CXX ASM)

# initialize the sdk
pico_sdk_init()

add_executable(SOS_Beacon)

target_sources(SOS_Beacon PRIVATE sos_beacon.c)

# Pull in our pico_stdlib which pulls in commonly used features
target_link_libraries(SOS_Beacon hardware_timer pico_stdlib pico_bootsel_via_double_reset)

# create map/bin/hex file etc.
pico_add_extra_outputs(SOS_Beacon)

