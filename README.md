# STM32 Encoder Distance & Velocity Measurement System

An embedded firmware project developed for the STM32F4 platform that implements high-precision distance and average velocity tracking using a rotary incremental encoder and hardware-level signal processing.

## 🚀 Key Features

- **Hardware-Driven Pulse Counting:** Configures `TIM2` in Encoder Mode (`TIM_ENCODERMODE_TI12`) to capture quadrature signals on Channels A/B automatically, minimizing CPU overhead.
- **Hardware Noise Filtering:** Implements an input capture filter (`ICFilter = 3`) to eliminate mechanical bounce and electrical noise from the encoder signals.
- **Real-Time Kinematics:** Calculates precise real-time distance ($mm$) and tracks average velocity ($mm/s$) computed over a 5-second sampling window.
- **Optimized Floating-Point Formatting:** Formats and prints floating-point metrics (`float`) to the screen using robust integer-splitting techniques (`sprintf`) to avoid heavy standard library overhead.
- **I2C Display Integration:** Streamlines output onto a 16x02 LCD backplane using the STM32 HAL I2C master driver (`hi2c1` at 100 kHz).
- **Hardware Interrupt / Reset Button:** Features a manual reset via GPIO pin `PA7` with software-debounce logic to re-zero the encoder tracking instantly.

## 🛠️ Hardware & Peripheral Configuration

### 1. Peripherals
- **TIM2:** Encoder Mode (TI12), Max Period (`4294967295`), Rising Edge Polarity for both channels.
- **I2C1:** Standard Mode (100k Bits/s), 7-bit addressing, driving the PCF8574 LCD adapter (Slave Address: `0x4E`).
- **GPIOA (Pin 7):** Input with internal Pull-up resistor (`GPIO_PULLUP`) for the Reset Button.
- **GPIOC (Pin 13):** Output Push-Pull (`GPIO_MODE_OUTPUT_PP`) to drive the onboard status LED.

### 2. Clock Tree Configuration
- Powered by the High-Speed Internal (**HSI**) oscillator.
- Core CPU System Clock (SYSCLK) configured up to **100 MHz** via the main PLL loop.

## 📂 Repository Structure

- `main.c` — Main application life cycle, peripheral initializations, calculation loop, and button polling.
- `Timer.c` / `Timer.h` — Encoder driving layer, handles hardware start/reset, ticks calculation, and mathematical conversion to millimeters ($mm$).
- `lcd.c` / `lcd.h` — Driver for the 16x02 LCD character display via 4-bit data streaming packed inside I2C frames.

## 📐 Mathematical Formulation

The physical distance conversion is managed inside the firmware layer by mapping the hardware encoder counter directly against the mechanical wheel profile using the following structured formulation:

| Equation | Parameter Definitions |
| :--- | :--- |
| $$\text{Distance (mm)} = \frac{\text{Timer Counter}}{\text{ENCODER}\_\text{PPR} \times \text{ENCODER}\_\text{X}} \times \text{ENCODER}\_\text{CIRC}\_\text{MM}$$ | • **Timer Counter**: Raw ticks from `TIM2` peripheral.<br>• **ENCODER_PPR**: Pulses Per Revolution of the sensor.<br>• **ENCODER_X**: Quadrature multiplication factor (4x decoding mode).<br>• **ENCODER_CIRC_MM**: Wheel circumference in millimeters. |
