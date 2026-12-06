# AVR Bench Station

A bare-metal desk station on the Arduino Mega 2560 (ATmega2560), written in C against the registers with no Arduino libraries.

When finished, it will show the time, temperature and humidity on an LCD, take settings from a rotary encoder, sound an alarm when a limit is crossed, and offer a small command shell over USB serial.

## Status

| Milestone | Description | Status |
| --- | --- | --- |
| M1 | Build system, UART driver, ring buffer, serial echo | Done |
| M2 | 1 ms system tick (Timer0) | Next |
| M3 | HD44780 LCD driver | |
| M4 | I2C driver and DS1307 real-time clock | |
| M5 | DHT11 temperature and humidity sensor | |
| M6 | Rotary encoder and menu | |
| M7 | Alarms, buzzer and EEPROM settings | |
| M8 | Logging and command shell | |
| M9 | Finish and publish | |


![Banner and echo in picocom](docs/images/m1-echo.png)

## Features so far

- UART driver written from the ATmega2560 datasheet: 115200 baud using double-speed mode (`U2X0`)
- Interrupt-driven receive: the RX interrupt stores bytes in a ring buffer and the main loop echoes them back
- `printf` routed to the UART through avr-libc's `FDEV_SETUP_STREAM`
- Lock-free single-producer, single-consumer ring buffer, with host unit tests run under AddressSanitizer and UBSan

## Build and flash

### Prerequisites (Fedora)

```sh
sudo dnf install avr-gcc avr-libc avrdude make gcc picocom
```

Your user needs to be in the `dialout` group to access the serial port.

### Commands

| Command | What it does |
| --- | --- |
| `make` | Build `main.elf` and `main.hex`, and print memory use |
| `make flash` | Build and flash the board through its bootloader |
| `make test` | Build and run the host unit tests |
| `make disasm` | Show the disassembly of the firmware |
| `make clean` | Remove build outputs |

The serial port defaults to `/dev/ttyACM0`. Override it with `make flash PORT=/dev/ttyACM1`.

### Seeing the output

```sh
picocom -b 115200 /dev/ttyACM0
```

The board prints a banner, then echoes back whatever you type. Exit picocom with `Ctrl-A` then `Ctrl-X`, and close it before running `make flash`, because it holds the port.

## Testing

`make test` compiles the ring buffer with the host `gcc` and runs the tests in `test/test_ring_buffer.c`, with `-Werror` and sanitizers enabled. The tests cover:

- empty buffer, single put/get, FIFO order
- filling to capacity, and rejecting a put when full
- wrap-around, including the free-running indices crossing 255 → 0
- a 1000-cycle stress test

## Project layout

```
main.c              application entry point
uart.c / uart.h     UART driver (polled transmit, interrupt-driven receive)
lib/                hardware-independent code (ring buffer)
test/               host unit tests
docs/               milestone notes and debugging log
```

## Documentation

- [M1 notes: UART and ring buffer](docs/m1-uart.md)
- [Debugging log](docs/debugging-log.md)
- [Milestones](docs/milestones.md)
