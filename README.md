# Woker

An Arduino-based alarm clock with integrated weather metrics.

## Hardware (BOM)

* **Microcontroller**: Arduino Uno R3
* **Display**: LCD1602 (4-bit parallel interface)
* **RTC Module**: DS1307 (I2C) + CR2032 battery
* **Passive components**:
  * 10 kΩ potentiometer (LCD contrast)
  * 220 Ω resistor (LCD backlight protection)
* **Future additions**: `# TODO: DHT11, KY-040 rotary encoder, buzzer, 3D-printed enclosure`

## Wiring (Pinout)

| Component | Component Pin | Arduino / Rail | Notes |
| :--- | :--- | :--- | :--- |
| **LCD1602** | `VSS` / `RW` / `K` | `GND` | Common ground |
| **LCD1602** | `VDD` | `5V` | Logic power |
| **LCD1602** | `V0` | 10 kΩ potentiometer wiper | Contrast adjustment |
| **LCD1602** | `A` | `5V` (via 220 Ω) | Backlight LED+ |
| **LCD1602** | `RS` | `D7` | Register select |
| **LCD1602** | `E` | `D8` | Enable |
| **LCD1602** | `D4`–`D7` | `D9`–`D12` | 4-bit data bus |
| **DS1307** | `VCC` / `GND` | `5V` / `GND` | Power |
| **DS1307** | `SDA` | `A4` | I2C data (`# TODO: verify`) |
| **DS1307** | `SCL` | `A5` | I2C clock (`# TODO: verify`) |

*Wiring photo: `# TODO: add docs/images/v1_breadboard.jpg`*

## Architecture

The project is split into independent hardware modules inside `src/`:

* `src/main.cpp`: Entry point (`setup()` and `loop()`). Initializes serial communication (`9600` baud), then orchestrates time reading and display.
* `src/clock.h` / `src/clock.cpp`: Manages the `DS1307` RTC module via `RTClib` and `Wire`.
  * `init_rtc()`: Initializes the RTC module and sets it to compile time (`__DATE__`, `__TIME__`) if it lost power (`!rtc.isrunning()`).
  * `get_datetime(RTC_DS1307 rtc)`: Returns the current `DateTime` and allows manual time setting over serial.
* `src/display.h` / `src/display.cpp`: Manages the `LCD1602` display via `LiquidCrystal`.
  * `init_display()`: Initializes the 16×2 LCD on pins `(7, 8, 9, 10, 11, 12)`.
  * `display_hour(LiquidCrystal lcd, DateTime now)`: Formats the time as `HH:MM:SS` via `snprintf` and prints it on row 0 (`setCursor(0, 0)`).

## Getting Started

* **Clone the repo**:
  ```bash
  git clone https://github.com/axelp-dev/woker
  ```

* **PlatformIO & Neovim setup**:
  ```bash
  # Create basic architecture (if starting from scratch)
  pio project init --board uno

  # Generate compile_commands.json for Neovim / clangd
  pio run -t compiledb
  ```

* **Build & Upload**:
  ```bash
  # Build only
  pio run

  # Build & upload
  pio run -t upload

  # Open serial monitor
  pio device monitor
  ```

## Usage

* **Setting the time via Serial Monitor (`9600` baud)**:
  Send a 19-character string in `YYYY-MM-DD HH:MM:SS` format (e.g., `2026-12-24 15:00:00`) followed by a newline (`\n`).

## Notes & Troubleshooting

* **macOS Apple Silicon (M1/ARM64)**: `# TODO: note Homebrew avr-gcc / avrdude symlinks and .clangd setup if needed`
* **Garbled characters on the LCD**: Check for loose connections on `D4`–`D7` and ensure `RW` is connected to `GND`, then press the Arduino Reset button.
