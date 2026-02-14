# STM32 OLED I2C Demo

## Description
This project demonstrates the use of a GME12864 OLED display connected via I2C to a STM32 NUCLEO-F411RE board. It includes hardware configuration via STM32CubeMX, firmware development in C, and testing of embedded communication and display rendering.

The project showcases practical experience with embedded systems, including debugging, signal validation, and workflow management in a hardware-software integration context.

## Key Technical Challenges
- Configured GPIO, SCL, and SDA pins to ensure correct I2C communication with the display.
- Established and tested reliable physical connections to hardware components.
- Used oscilloscope and multimeter to monitor signals and debug the STM32 output.
- Implemented display routines and tested rendering on the OLED via I2C.
- Managed a complete embedded software workflow from hardware setup to flashing and testing firmware.

## Screenshots

<img src="doc/OLED_FILL.jpg" alt="Fill OLED Example" width="300"/><br>

<img src="doc/OLED_Triangle.jpg" alt="Triangle Display on OLED" width="300"/><br>

<img src="doc/OLED_Wiring.jpg" alt="Wiring Configuration to STM32" width="300" style="transform: rotate(180deg);"/><br>


## Build/Flash

```bash
make clean
make
st-flash write build/stm32-oled-I2C-demo.bin 0x08000000
```

## Tools and Technologies
- C – Firmware development
- arm-none-eabi-gcc – STM32 compiler
- st-flash / st-util – Flashing and debugging tools
- STM32CubeMX – Hardware configuration and code generation
- macOS – Development environment
