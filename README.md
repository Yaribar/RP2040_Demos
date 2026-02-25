# RP2040_Demos

Pico SDK demo projects for the Raspberry Pi Pico (RP2040).

## Projects

| Demo | Description |
|------|-------------|
| **SOS_Beacon** | Morse code SOS pattern on the onboard LED using a timer-driven state machine |
| **Serial_Blink** | LED blink with adjustable speed via USB serial input (keys 1-9) |

## Prerequisites

- [Pico SDK](https://github.com/raspberrypi/pico-sdk) installed locally
- `arm-none-eabi-gcc` toolchain
- CMake >= 3.13

## Build

Each demo is a standalone project. To build one:

```bash
cd <demo_directory>

# Copy pico_sdk_import.cmake from your SDK installation
cp $PICO_SDK_PATH/external/pico_sdk_import.cmake .

mkdir build && cd build
cmake .. -DPICO_SDK_PATH=<path_to_pico_sdk>
make
```

Then copy the `.uf2` file to the Pico in BOOTSEL mode.
