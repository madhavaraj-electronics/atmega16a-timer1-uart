# ATmega16A Timer1 Measurement & UART Output

Bare-metal AVR C/C++ firmware for the **ATmega16A** demonstrating 16-bit **Timer1** in Normal Mode. It clears `TCNT1`, runs the timer with no prescaler (`CS10`) across a `5000 µs` delay, captures the elapsed tick count, converts it to a floating-point value, and transmits it repeatedly over UART every 300 ms.

## Target Hardware

- **MCU / Board:** ATmega16A (`atmelavr`, `ATmega16`)
- **Clock Frequency:** `10 MHz` (`#define F_CPU 10000000UL`)
- **Programmer:** Custom upload protocol (`upload_protocol = custom`)

## Pinout / Wiring

| ATmega16A Pin | Function | Connection |
| ------------- | -------- | ---------- |
| `PD1` (`TXD`) | Hardware USART TX* | USB-UART adapter `RX` (or serial terminal) |
| `VCC` | Power | Regulated 5 V power rail |
| `GND` | Ground | Common ground |

\* UART pin/baud configuration is defined inside the external `<uart_transmit.h>` library header.

## Behavior Notes

- Timer1 runs in Normal Mode (`TCCR1A = 0x00`, `TCCR1B = (1 << CS10)`, prescaler = 1).
- At `F_CPU = 10 MHz`, a `5000 µs` delay corresponds to ~50,000 ticks (within the 16-bit `TCNT1` range of `0–65535`).
- `src/main.cpp` calculates `time = count / 1000000.0` and formats it to 3 decimal places via `dtostrf` before calling `UART_Send(total_time)` every 300 ms. *(Note: dividing by `1000000.0` assumes a 1 MHz tick rate; divide by `10000000.0` if converting 10 MHz ticks directly to seconds.)*

## Required Libraries & Dependencies

- Standard AVR-Libc headers: `<avr/io.h>`, `<util/delay.h>`, `<stdio.h>`, `<stdint.h>`, `<stdlib.h>`
- External custom library (not bundled in this repository — place in PlatformIO `lib/` or global library path):
  - `<uart_transmit.h>` (provides `UART_Start()` and `UART_Send()`)

## Build & Flash Instructions (PlatformIO)

1. Place `src/main.cpp` inside a PlatformIO project configured with:

   ```ini
   [env:ATmega16]
   platform = atmelavr
   board = ATmega16
   upload_protocol = custom
   ```

   Configure your ISP programmer settings as needed and make sure `<uart_transmit.h>` is available in `lib/`.

2. Build the firmware:

   ```bash
   pio run
   ```

3. Upload to the ATmega16A:

   ```bash
   pio run --target upload
   ```
