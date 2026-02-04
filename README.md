# STM32 ILI9341 TFT Display Driver

This project implements an ILI9341 TFT LCD driver for STM32G431 microcontroller.

## Hardware

- **MCU**: STM32G431 (Nucleo-G431RB board)
- **Display**: ILI9341 240x320 TFT LCD with touch controller
- **Communication**: SPI

## Features

- ILI9341 display driver with hardware SPI support
- Touch screen controller support
- Custom font rendering
- Graphics primitives (lines, rectangles, circles, etc.)
- DMA-accelerated transfers

## Project Structure

```
├── Core/               # Main application code
│   ├── Inc/           # Header files
│   └── Src/           # Source files
├── Drivers/
│   ├── ili9341/       # ILI9341 driver implementation
│   ├── CMSIS/         # ARM CMSIS libraries
│   ├── STM32G4xx_HAL_Driver/  # STM32 HAL libraries
│   └── BSP/           # Board Support Package
├── cmake/             # CMake configuration files
└── build/             # Build output directory
```

## Building

This project uses CMake with Ninja generator:

```bash
# Configure the project
cmake --preset Debug

# Build
cmake --build --preset Debug
```

## Flashing

Flash the generated `.elf` or `.bin` file to your STM32 board using your preferred method (ST-Link, OpenOCD, etc.).

## Credits

This project is based on the excellent [stm32-ili9341](https://github.com/afiskon/stm32-ili9341) library by afiskon.

## License

See individual source files for licensing information.
