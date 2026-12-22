# Automatic night light

Cover a light-dependent resistor (LDR) to turn on the green LD2 LED on a NUCLEO-F401RE. Uncover it in bright light to turn the LED off.

## Wiring

With power disconnected, connect one LDR lead to 3V3 and its other lead to A0 (PA0). Connect a 10 kΩ resistor between that same A0 pin and GND. Use the onboard LED on PA5.

## How it works

The LDR and resistor form a voltage divider. In darkness the LDR resistance increases, so the voltage at A0 falls. ADC1 converts this voltage to a number from 0 to 4095 every 100 ms.

| Example reading in sequence | LED | Reason |
| --- | --- | --- |
| 2000 | Off | Bright |
| 1100 | On | Below 1200 |
| 1400 | On | Keep previous state |
| 1700 | Off | Above 1600 |
| 1400 | Off | Keep previous state |

This gap between thresholds is called hysteresis. To calibrate, set a breakpoint at update_light and record readings in light and darkness. Choose two thresholds between those readings with DARK_LEVEL lower than LIGHT_LEVEL. The numbers above are examples.

## Interview explanation

“I used an ADC to measure light through a voltage divider. I used separate on and off thresholds so a small change in light would not make the LED flicker.”

## Setup

Create a C project for NUCLEO-F401RE in STM32CubeIDE with STM32CubeMX and the STM32F4 HAL. Enable ADC1 IN0 on PA0 and set PA5 to GPIO_Output. Generate the project with the ADC driver enabled.

Replace the generated Core/Src/main.c with this main.c. Keep the generated startup, HAL drivers, interrupt handlers and linker script. The example uses the default reset clock. Build and flash using the onboard ST-LINK. Regenerating code can overwrite main.c.

This is a HAL source example. Board testing is pending.

[Board manual](https://www.st.com/resource/en/user_manual/dm00105823.pdf) · [STM32F401 reference manual](https://www.st.com/resource/en/reference_manual/DM00096844.pdf)
