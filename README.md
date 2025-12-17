# STM32 Bare-Metal ADC → DMA → UART Example

## Overview
This project demonstrates a bare-metal implementation on the STM32F401 Blackpill.
A hardware timer generates a 100 Hz trigger which starts ADC conversions.
The ADC result is transferred to memory using DMA, and upon DMA completion,
the ADC value is transmitted via UART and displayed on a serial terminal.

No HAL, RTOS, or Arduino libraries are used. All peripherals are configured
directly through hardware registers using CMSIS definitions.


## Hardware Used
- STM32F401 Blackpill
- USB-to-TTL converter
- Potentiometer or analog source for ADC input


## Peripheral Configuration
- **TIM2** configured at 100 Hz
- **ADC1** triggered by TIM2 TRGO
- **DMA2 Stream0** transfers ADC data to memory
- **USART2** configured at 115200 baud for serial output


## Pin Configuration
| Function  | Pin |
|-----------|-----|
| ADC Input | PA0 |
| UART TX   | PA2 |
| GND       | GND |


## How It Works
1. TIM2 overflows at 100 Hz and generates a TRGO event
2. ADC1 starts conversion on external trigger
3. DMA transfers ADC result to memory
4. DMA transfer-complete interrupt fires
5. ADC value is transmitted via UART


## How to Run
1. Build and flash the firmware using ST-Link
2. Connect PA2 to USB-TTL RX
3. Open PuTTY or any serial terminal
4. Configure serial at 115200 baud
5. Observe ADC values updating at 100 Hz


## Output
ADC values are printed continuously on the serial terminal.
Optional GPIO toggling can be used to verify timing on an oscilloscope.


## Notes
- Startup file is based on standard STM32 CMSIS startup structure
- System clock assumed to be 84 MHz
- Designed for STM32F401 Blackpill


## Author
Atish Kumar Singh
