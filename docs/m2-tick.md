# M2: A 1ms System Tick

## Goal
Timer0 in CTC mode firing an interrupt every millisecond, a `hal_millis()` function, and every delay loop replaced with tick-based timing.

**Done when:** the LED blinks from the tick while the main loop stays free, and an `uptime` command prints the right value.

## Status
- [x] Timer maths worked out on paper: prescaler 64, `OCR0A` = 249
- [x] `hal_timer.c` / `hal_timer.h`: `hal_tick_init()`, `TIMER0_COMPA` ISR, `hal_millis()`
- [x] `time_util`: wrap-safe `time_elapsed()`, with host tests
- [x] LED blinks from the tick; `<util/delay.h>` removed
- [x] Line buffer with backspace and overflow guard
- [x] `uptime` command
- [x] `format_uptime()` in `lib/format.c`, with host tests
- [ ] Stopwatch drift check written up
- [ ] Tag `m2-tick`, update README, photo

## What the tick is for

The program needs to know "what time is it?" so it can do things like "toggle the LED every second" without stopping everything in `_delay_ms()`. Timer0 counts in hardware and interrupts once per millisecond; the ISR adds 1 to a counter. The main loop never waits. On every pass it asks "has enough time passed?" and moves on if not, so serial echo stays instant while the LED blinks.

```
Timer0 hardware: 0, 1, 2 ... 249 -> clear -> TIMER0_COMPA ISR: ms_ticks++
                                                                   |
main loop:  hal_millis() --> time_elapsed(now, last, interval)? --> act, last += interval
```

## Timer maths

| Quantity | Value | Why |
|---|---|---|
| CPU clock | 16 MHz | Arduino Mega 2560 |
| Prescaler | 64 | 16 MHz / 64 = 250 kHz, so one count every 4 µs |
| Counts per ms | 250 | 1 ms / 4 µs |
| `OCR0A` | 249 | CTC counts from 0 *up to and including* `OCR0A`, so 0..249 is 250 counts |

Other prescalers don't fit: /8 needs 2000 counts (too big for 8 bits), and /256 needs 62.5 (not a whole number).

## Register setup

| Register | Value | Why |
|---|---|---|
| `TCCR0A` | `1 << WGM01` | Mode 2, CTC with `OCR0A` as TOP (WGM02:0 = 010). `WGM01` is in **A**, `WGM02` is in **B** |
| `OCR0A` | 249 | TOP value |
| `TIMSK0` | `1 << OCIE0A` | Enable the compare-match-A interrupt |
| `TCCR0B` | `(1 << CS01) \| (1 << CS00)` | clk/64. Written **last**, because a non-zero clock select starts the timer |

The registers are written with `=`, not `|=`, so every other bit starts at zero and the timer is in a known state whatever ran before. The hardware clears the `OCF0A` flag automatically when it enters the ISR.

## Key decisions
| Decision | Choice | Why |
| --- | --- | --- |
| Tick source | Timer0, CTC, 1 ms | 8-bit timer is enough; Timer1 is saved for the buzzer in M7 |
| Counter type | `static volatile uint32_t` | 16 bits would wrap after 65 s; 32 bits lasts about 49.7 days. `static` so only `hal_millis()` can read it |
| ISR | Only `ms_ticks++` | Runs 1000 times a second; anything slow steals time from everything else |
| Reading the counter | Copy inside `ATOMIC_BLOCK(ATOMIC_RESTORESTATE)` | See below |
| Elapsed check | `time_elapsed(now, start, interval)` in `lib/` | Wrap-safe unsigned subtraction, host-testable |
| Periodic timing | `last += interval`, not `last = now` | Keeps events locked to the grid, so a late pass doesn't push every later event back |
| Uptime formatting | Pure `format_uptime()` in `lib/`, printing in `main.c` | `lib/` never depends on hardware, so it can be tested on the host |

## Why `hal_millis()` needs `ATOMIC_BLOCK`

The AVR is 8-bit, so reading a `uint32_t` takes four separate byte loads, and the ISR can fire between them:

1. `ms_ticks` = `0x0000FFFF`. Main reads the low byte: `0xFF`.
2. The ISR fires, and `ms_ticks` becomes `0x00010000`.
3. Main reads the other three bytes: `0x00, 0x01, 0x00`.
4. Main gets `0x000100FF`, which is 255 ms in the future.

That's a rare, random glitch that's very hard to reproduce. `ATOMIC_BLOCK` turns interrupts off for those four loads; a tick that arrives meanwhile is delayed by a few cycles, not lost.

`ATOMIC_RESTORESTATE` puts the interrupt flag back to whatever it was before, while `ATOMIC_FORCEON` would always turn interrupts on. That matters if `hal_millis()` is ever called while interrupts are deliberately off, e.g. during the DHT11 read in M5.

`volatile` alone isn't enough: it makes the compiler re-read memory each time, but it doesn't make the four-byte read atomic.

## Wrap-safe elapsed time

```c
return now - start >= interval;
```

Unsigned subtraction wraps modulo 2³², so `now - start` is the true elapsed time even when the counter has wrapped between `start` and `now`: `244 - 0xFFFFFF00` = 500. This holds as long as the real elapsed time is under about 49.7 days. Comparing `now >= start + interval` instead would break at the wrap.

## The `uptime` command

The main loop keeps typed characters in a `char line[32]` until Enter:

- **Normal character:** stored and echoed, but only while `len < LINE_MAX - 1`. One slot is kept for the `'\0'`, so the array can never overflow. Extra characters are dropped.
- **Backspace** (`'\b'` or `0x7F`; picocom sends DEL): if there's a character, `len--` and send `"\b \b"` (back, overwrite with a space, back again).
- **Enter:** print `\r\n`, terminate the string, *then* call `handle_line()`, then reset `len`.

`handle_line()` compares with `strcmp` (which returns 0 on a match). An empty line prints nothing, and anything else prints "Unknown command".

`format_uptime(ms, out, n)` writes `HH:mm:ss.mmm` into a buffer that the caller provides. The caller owns the memory because a function can't return a local array (it's gone when the function returns), and the heap is best avoided on an 8 KB AVR. `n` is passed separately because inside the function `out` is just a pointer, and `snprintf` uses it to never write past the end. The longest possible output is `1193:02:47.295` (14 characters plus `'\0'`), so a 16-byte buffer is enough.

### Tests (`test/test_format.c`)
1. 0 ms → `00:00:00.000`
2. 5 ms → `00:00:00.005` (milliseconds padded to 3 digits)
3. 83456 ms → `00:01:23.456` (each unit separated correctly)
4. 90000000 ms → `25:00:00.000` (hours don't wrap at 24)
5. `UINT32_MAX` → `1193:02:47.295` (largest value fits in 16 bytes)
6. A 6-byte buffer → `00:01` (truncated safely, no overflow under ASan)

## Bugs found along the way

**`printf` format sizes differ between host and target.** `format_uptime` printed the `uint32_t` hours with `%02u`. On the 64-bit host, `uint32_t` is `unsigned int`, so `%u` is correct and every host test passed. On the AVR, `int` is 16 bits and `uint32_t` is `unsigned long`, so `%u` read only 2 of the 4 bytes and every later argument came out shifted: 83456 ms would print as `00:00:01.023`. avr-gcc did warn (`-Wformat`), but the warning went unnoticed because `make` printed it once and later builds were up to date. Fix: `%02lu` with an `(unsigned long)` cast, which is correct on both. **Lesson:** host tests can't catch type-size differences on the target, so target-build warnings matter too. Consider adding `-Werror` to the AVR `CFLAGS`.

**Header contained a function body.** `format.h` had `void format_uptime(...) {};`, which turned the declaration into an empty definition in every file that included it, and the build failed with "redefinition of 'format_uptime'". Headers hold declarations ending in `;`; the body lives in the `.c` file. Including `format.h` at the top of `format.c` lets the compiler check that the two match.

**Terminating the line after handling it.** The first version called `handle_line(line)` before `line[len] = '\0'`, so `strcmp` read past the typed characters into stale data. Terminate first, then handle.

## Measurements

| Check | Result |
|---|---|
| Flash / RAM | 3092 bytes (1.2%) / 153 bytes (1.9%) |
| LED | Toggles every 1000 ms (on 1 s, off 1 s) while echo stays instant |
| `uptime` vs stopwatch at ~1 min | _TODO_ |
| `uptime` vs stopwatch at ~10 min | _TODO_ |

Any drift comes from the tolerance of the 16 MHz clock source, not the code: the timer divides the clock exactly.

## Glossary
**DS** = ATmega2560 datasheet

**Timer/counter.** A hardware register that counts clock ticks by itself, without the CPU. Timer0 is 8-bit (0–255). *DS: "8-bit Timer/Counter0 with PWM".*

**Prescaler.** Divides the CPU clock before it reaches the timer, so the timer counts slower. Timer0 offers 1, 8, 64, 256 and 1024. *DS: Timer0 "Clock Select Bit Description" table.*

**CTC (Clear Timer on Compare match).** The timer counts up to `OCR0A`, then clears to 0 and sets a flag (optionally firing an interrupt). This gives an exact period without reloading anything in software. *DS: Timer0 "Modes of Operation".*

**OCR0A / TOP.** Output Compare Register A. In CTC mode it's the highest value the counter reaches.

**TIMSK0 / OCIE0A.** Timer0 interrupt mask register; `OCIE0A` enables the compare-match-A interrupt.

**TIMER0_COMPA_vect.** avr-libc's name for the Timer0 compare-match-A interrupt vector, used with `ISR()`.

**System tick.** A regular periodic interrupt used as the program's clock. On the STM32 the equivalent is SysTick.

**Blocking vs non-blocking.** `_delay_ms(500)` blocks: the CPU does nothing else for 500 ms. Checking `time_elapsed()` each loop pass is non-blocking.

**Torn read.** Reading a multi-byte value while an interrupt changes it halfway through, giving a value that never existed.

**Caller-provided buffer.** The caller allocates the memory and passes a pointer plus its size; the function writes into it. Avoids returning pointers to local variables and avoids the heap.

**Format specifier sizes.** `%u` expects `unsigned int` (16-bit on AVR, 32-bit on x86-64); `%lu` expects `unsigned long` (32-bit on AVR, 64-bit on x86-64). Cast fixed-width types to match the specifier. *avr-libc `<stdio.h>` docs, `vfprintf`.*

## References
- ATmega2560 datasheet: "8-bit Timer/Counter0 with PWM" (modes, register descriptions, clock select table), "Interrupts" (vector table)
- avr-libc reference manual: `<util/atomic.h>`, `<avr/interrupt.h>`, `<stdio.h>` (`snprintf` and the format specifiers)
- K. N. King, *C Programming: A Modern Approach*, ch. 22 (`printf` conversion specifications)
