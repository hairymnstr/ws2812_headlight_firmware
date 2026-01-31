# WS2812 Headlight Firmware

This is the firmware for my WS2812 headlight project.  The hardware consists of a pair of PCBs with power supply, control and communications on one and 61 WS2812 programmable LEDs in a circular pattern on the other.

The hardware for this project was sponsored by [PCBWay](https://pcbway.com)

## Firmware structure

At the moment this is a minimal implementation to test that all of the lights work.  The driver is somewhat hardcoded to the size of the LED array at the moment.  Mostly the project is constructed and configured with ST's CubeMX software.  In addition to the Cube generated files is the custom driver for the pixel array in `App/Src/ws2812_driver.c`.  The WS2812 driver utilises the SPI peripheral configured in 6 bit mode with a clock speed to make 1 bit equal to 200ms.  The STM32H5 SPI peripheral has a short activation period when starting a new transfer of about 200ms.  If the peripheral is allowed to go into idle state this causes the first LED to light up green (MSB of the green byte is always a 1 becuase of the extra 200ms).  To avoid this the FIFO of the SPI peripheral is constantly stuffed with 0 bytes unless there's a frame to transmit.

## Building

You need `arm-none-eabi-gcc` installed, I was using GCC 14.2 from ARM.

    cmake -B build --preset=Debug
    cmake --build build

Alternatively if you use VSCode it should be the default build action.

## Flashing

The debug configuration for the project and the hardware are designed to work with the Raspberry Pi Pico Debugger.  The MCU can also be flashed via the ST serial bootloader using the boot and reset buttons provided and the UART connection on the JST header (again designed for the Raspberry Pi Pico Debugger but will work with any 3.3V logic level serial adapter).