# pico-turbine-controller

<img src="docs/fan-controller-front-side.jpg" alt="fan-controller-front-side" width="300">

Fan (blower) speed controller for a 12 V / 3 A blower, built on RP2040.
Control: rotary encoder. Display: 2-digit 7-segment. Regulation: MCP41050
digital potentiometer in the XL4015 feedback network.

## Hardware

- MCU: RP2040 (Raspberry Pi Pico or compatible)
- DC-DC: XL4015 (buck), Vin = 12 V (PC PSU)
- Digital pot: MCP41050 (SPI, 50 kΩ, 256 steps)
- FB divider:
  - R2 = 50 kΩ (Vout → FB)
  - R1 = 5 kΩ + (MCP || 15 kΩ) (FB → GND)
  - Vout = 1.25 · (1 + R2 / R1)
- Load: 12 V / 3 A blower
- Encoder: quadrature, 2 pins
- Display: 2-digit 7-segment, common cathode, multiplexed.
  Anodes driven via PNP transistors (active-low), cathodes direct from GPIO.

## Pinout
Defaults below; pin assignments live in `config.h` (edit there if re-routed).

| Function               | Pin        |
|------------------------|------------|
| ENC_A                  | GP0        |
| ENC_B                  | GP1        |
| ANODE_1                | GP3        |
| ANODE_2                | GP4        |
| CATHODE_A-G            | GP5-11     |
| MCP_CS                 | GP17       |
| MCP_SCK (SPI0)         | GP18       |
| MCP_TX  (SPI0)         | GP19       |
| FB / SHUTDOWN          | GP28       |

## Behaviour

Encoder value — 0..99, shown on the display.

| Value  | MCP state           | FB pin          | XL4015 output         |
|--------|---------------------|-----------------|-----------------------|
| 0      | shutdown            | pull-up (on)    | ~2 V (blower stopped) |
| 1      | shutdown            | high-Z          | ~4.4 V (min speed)    |
| 2..99  | write via value map | high-Z          | ~5.2 … 11.5 V         |

- **value = 0** — "stop": MCP in shutdown, and the FB pin is pulled up by
  the RP2040 internal pull-up (~50 kΩ to 3.3 V). XL4015 can no longer hold
  FB at 1.25 V and collapses to its minimum (~2 V). Enough to stop the
  blower.
- **value = 1** — "minimum": MCP in shutdown (wiper disconnected); only the
  15 kΩ shunt remains in the divider → R1 = 20 kΩ → ~4.4 V. The blower
  starts.
- **value = 2..99** — operating range: MCP written via `MCP_VALUE_MAP`,
  Vout rises from ~5.2 V to a ceiling set by Vin (XL4015 is a buck; at
  Vin = 12 V it cannot exceed ~11.5 V).

Encoder: rotation changes the value. Direction is inverted relative to the
"natural" one (clockwise = decrease) — this suits the physical mounting on
this board.

## Build

- CMake + pico-sdk
- Libraries: `pico_stdlib`, `hardware_spi`, `hardware_pio`, `hardware_gpio`,
  `hardware_timer`
- PIO program: `quadrature_encoder.pio` (from pico-examples)

## Files

| File            | Purpose                                                  |
|-----------------|----------------------------------------------------------|
| `main.c`        | Main loop: read encoder → display → drive VFB            |
| `encoder.c/.h`  | Quadrature encoder via PIO, clamped to 0..99             |
| `display.c/.h`  | 2-digit 7-segment display, 3 ms refresh timer            |
| `vfb_ctrl.c/.h` | MCP41050 over SPI, FB pin control, value map             |
| `config.h`      | Pinout                                                   |

