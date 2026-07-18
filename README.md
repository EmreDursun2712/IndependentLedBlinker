# Independent LED Blinker

[![CI](https://github.com/EmreDursun2712/IndependentLedBlinker/actions/workflows/ci.yml/badge.svg)](https://github.com/EmreDursun2712/IndependentLedBlinker/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-Uno%20%7C%20native-orange.svg)](https://platformio.org/)

Non-blocking control of three LEDs on an Arduino Uno, each with its **own** ON/OFF
timing. The blink logic is `millis()`-based (never `delay()`), so no LED blocks
another — and the timing state machine is isolated from the Arduino API so it can
be **unit-tested on a host PC**.

> Originally a CENG 3006 (Introduction to Embedded Systems) assignment,
> re-engineered into a small, tested, CI-backed C++ project.

## Behaviour

| LED  | Pin | ON time | OFF time |
|------|:---:|:-------:|:--------:|
| LED1 |  5  | 1000 ms |  750 ms  |
| LED2 |  6  |  500 ms |  250 ms  |
| LED3 |  7  | 1500 ms | 1250 ms  |

Each LED runs on its own cycle; because the loop never blocks, all three are
serviced continuously and blink independently.

## Why this is more than a `delay()` sketch

- **No copy-paste.** The per-LED `if/else` block is replaced by a reusable
  [`Blinker`](lib/Blinker/Blinker.h) class. Adding a fourth LED is a single line
  in the config table in [`src/main.cpp`](src/main.cpp).
- **Testable core.** [`Blinker`](lib/Blinker/Blinker.h) has zero Arduino
  dependencies, so its timing is verified with a **fake clock** in
  [native unit tests](test/test_blinker/test_blinker.cpp) — no hardware required.
- **Rollover-safe.** Timing uses unsigned arithmetic, so it stays correct across
  the `millis()` wrap-around (~49.7 days). This is covered by a test.
- **CI.** Every push builds the Uno firmware **and** runs the unit tests via
  [GitHub Actions](.github/workflows/ci.yml).

## Architecture

```
src/main.cpp            Thin Arduino layer: config table + pin I/O only
lib/Blinker/            Pure, portable timing state machine (no Arduino.h)
test/test_blinker/      Native unit tests driven by a fake clock (Unity)
```

The rule: **logic in `lib/`, hardware in `src/`.** `update(now)` decides *when*
to flip; `main.cpp` decides *how* to flip the physical pin.

## Build, upload, test

Requires [PlatformIO](https://platformio.org/install).

```bash
# Compile the firmware for the Arduino Uno
pio run -e uno

# Upload to a connected Uno
pio run -e uno -t upload

# Run the unit tests on your PC (no board needed)
pio test -e native
```

## Wiring

Each LED anode connects to its pin (5 / 6 / 7) through a 220 Ω resistor; cathodes
go to GND. See [docs/WIRING.md](docs/WIRING.md).

## Project structure

```
independent-led-blinker/
├── platformio.ini              # uno (firmware) + native (test) environments
├── src/main.cpp                # config table + Arduino I/O
├── lib/Blinker/
│   ├── Blinker.h               # public API + docs
│   └── Blinker.cpp             # rollover-safe state machine
├── test/test_blinker/
│   └── test_blinker.cpp        # fake-clock unit tests
├── docs/WIRING.md              # pin map / circuit notes
└── .github/workflows/ci.yml    # build + test on every push
```

## License

[MIT](LICENSE) © 2026 Emre Dursun
