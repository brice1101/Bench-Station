# Milestones

## M1: Build system and serial output

Build Makefile, register-level blink, a UART driver with interrupt-driven receive into a ring buffer, and printf routed to the UART

**Done when**: `make flash` works from the terminal, the board prints a banner, and echoes back what I type. The ring buffer has host unit tests

## M2: A 1ms system tick

Build Timer0 in CTC mode firing an interrupt every millisecond, a `hal_millis()` function, and tick-based timing in place of every delay loop

**Done when**: the LED blinks from the tick while the main loop stays free, and an `uptime` command prints the right value