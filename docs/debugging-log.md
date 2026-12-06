# Debugging log

An entry for every bug that took more than 30 minutes, written while debugging.

## Serial echo "not working" (M1, step 3a)

**Date:** 6 Dec 2026

**Time spent:** 30 minutes

**Symptom:** After adding polled receive and echo, typing into picocom seemed to do nothing. I expected each letter to appear twice: once as I typed it and once as the board's echo. I only ever saw one copy, and pressing Enter didn't move to a new line.

**Hypotheses:**
- The receiver wasn't enabled (`RXEN0` missing, or overwritten by a later write to `UCSR0B`)
- `uart_getc` was polling the wrong flag
- The board was still running old firmware
- A baud rate mismatch on the receive side

**Investigation:**
- Reviewed `uart_init` and `uart_getc` against the datasheet. `RXEN0` was set, and `uart_getc` waited on `RXC0` and then read `UDR0`. Both were correct.
- Checked that `main.hex` was newer than every source file, so the build was up to date.
- Transmit worked: the "Hello" banner printed once at startup. That ruled out baud rate and wiring for the TX direction, and confirmed the new firmware was running (the old firmware printed every 5 seconds).
- Watched the board's RX LED while typing: it blinked on every key, so the bytes were reaching the ATmega2560.

**Root cause:** Not a bug in the firmware. picocom has **local echo off** by default: it never prints what you type, only what comes back down the serial line. The single copy of each letter I could see *was* the board's echo. Enter appeared to do nothing because it sends only `\r` (carriage return), which moves the cursor back to the start of the line without a line feed.

**Fix:** No firmware fix was needed for the echo. I added `\r` → `\r\n` handling in the main loop's echo so that Enter starts a new line.

**How to confirm next time:** Comment out the `uart_putc` echo and reflash: nothing appears when typing. Or run `picocom --echo`: every letter appears twice.

**Lesson:** Check what the tool itself does before assuming the firmware is broken. Write down exactly what I see, and what I expected to see, before changing anything; here, the expectation was wrong, not the code.
