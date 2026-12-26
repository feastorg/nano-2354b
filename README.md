# nano-2354b

A Nano-format RP2354B development board: RP2354B (QFN-80, dual core, 2 MB flash inside), USB-C on
the chip's own USB, TPS54202 buck from VIN, the classic Nano pinout. 43.18 × 17.78 mm, four
layers, parts on both sides.

**This is a 3.3 V board.** A0 to A3, A6 and A7 take 3.3 V at most, always. The other pins take
5 V only while the board is powered. Read [5 V signals](#5-v-signals) before plugging it into a
5 V carrier.

**Board:** KiCad project in [`hardware/`](hardware/) · details in [`grain.yaml`](grain.yaml)

## Status

- Revision: r1, routed, not ordered. ERC has no findings. DRC with schematic parity has no errors and no
  unconnected items, with 10 warnings: 7 for J1's, J2's and J3's silkscreen at the board edge, and 3 for
  the footprints of C17, C18 and U1, edited on purpose (see [Layout](#layout)).
- Two things to settle before ordering: L2's orientation at JLC, and the chip stepping. See
  [Before ordering](#before-ordering).

## Pin map

Checked against the RP2350 datasheet's pin list (14.8.2) and function table (Table 677).

| Nano pin | GPIO | U1 pin | Function used | PWM | 5 V while powered |
| --- | --- | --- | --- | --- | --- |
| D0 / RX | 5 | 2 | UART1 RX | 2B | yes |
| D1 / TX | 4 | 1 | UART1 TX | 2A | yes |
| D2 | 6 | 3 | | 3A | yes |
| D3 | 7 | 4 | | 3B | yes |
| D4 | 8 | 6 | | 4A | yes |
| D5 | 9 | 7 | | 4B | yes |
| D6 | 10 | 8 | | 5A | yes |
| D7 | 11 | 9 | | 5B | yes |
| D8 | 12 | 11 | | 6A | yes |
| D9 | 13 | 12 | | 6B | yes |
| D10 / SS | 17 | 17 | SPI0 CSn | 0B | yes |
| D11 / MOSI | 19 | 19 | SPI0 TX | 1B | yes |
| D12 / MISO | 20 | 20 | SPI0 RX | 2A (shared with D1) | yes |
| D13 / SCK, LED L | 34 | 43 | SPI0 SCK | 9A | yes |
| A0 | 40 | 49 | ADC0 | 8A | **no** |
| A1 | 41 | 52 | ADC1 | 8B | **no** |
| A2 | 42 | 53 | ADC2 | 9A (shared with D13) | **no** |
| A3 | 43 | 54 | ADC3 | 9B | **no** |
| A4 / SDA | 36 | 45 | I2C0 SDA, no ADC | 10A | yes |
| A5 / SCL | 37 | 46 | I2C0 SCL, no ADC | 10B | yes |
| A6 | 46 | 57 | ADC6 | 11A | **no** |
| A7 | 47 | 58 | ADC7 | 11B | **no** |
| RESET (both) | RUN | 35 | reset, active low | | yes |
| AREF | | | 3.3 V output, see below | | tolerated |

- D2 to D9 are GPIO *n* + 4. Two pins that share a PWM channel cannot carry different duty cycles.
- A4 and A5 cannot read analog voltages. The ADC pins are not 5 V tolerant and a carrier may pull
  the I2C bus up to 5 V, so SDA and SCL sit on GPIO36 and 37, which are.
- D13 and up are above GPIO31: a PIO program that uses them needs its GPIO base set to 16.
- The other 26 GPIOs are not brought out.
- AREF is not an input. The RP2350 has no reference pin: the ADC measures against its supply,
  ADC_AVDD. The header pin shows that supply through R10 (10k), so a carrier can sense it. A
  capacitor there is harmless. 5 V there pushes 0.17 mA into the 3.3 V rail, less than the power
  LED alone draws. Firmware that calls for an external reference gets the 3.3 V supply instead.
- A pull-up that has to track the ADC reference, such as the 12.7k SLOT_ID pull-up on A3 in the draft Slice
  Interface 2, goes to the 3V3 pin, not to AREF. AREF has R10 (10k) in series, which would add to the
  pull-up and skew the reading. The 3V3 rail and ADC_AVDD differ only by the drop across R9 (33 Ω).

## 5 V signals

RP2350 datasheet, Table 1680: a digital GPIO (GPIO0 to 39, RUN, SWD) takes 5.5 V with IOVDD at
3.3 V, 4.2 V with IOVDD at 2.5 V, and 3.63 V with IOVDD at 1.8 V or off. GPIO40 to 47 never take
more than IOVDD + 0.5 V. The board adds no level shifting, dividers or clamps.

So a carrier's 5 V pull-up is safe once the board's 3.3 V rail is up, and over the limit before that:

- **The carrier feeds the 5V pin** (most Slices): U4, the 3.3 V regulator, is enabled by its own
  input, so 3.3 V starts with the 5 V rail. If the pull-ups come from that same rail and it ramps
  slowly, they stay close to IOVDD all the way up. If the rail steps, the pins can sit above
  3.63 V until 3.3 V is up: 20 µs typical unloaded, and at most about 1.3 ms if U4 charged the
  rail's 20 µF (nominal) at its 50 mA short-circuit limit (Diodes DS39724).
- **The board makes its own 5 V from VIN while the pull-ups are already live**: 3.3 V waits for the
  buck's 5 ms soft start (TI SLVSDG7A). For that time the pins are over their absolute maximum.
  Pull the bus up from this board's 5V pin, or to 3.3 V.
- **The board is off and the carrier's 5 V stays on**: over the maximum for as long as it lasts.
  Do not run a carrier this way.

The pull-up resistor limits the current, but the datasheet gives no current that makes this safe.
D1 (green, `3V3`) is on the 3.3 V rail. It can glow before the rail is fully up, so it does not prove that the pins
can take 5 V.

A 3.3 V output high is at least 2.62 V, enough for a 5 V part with TTL inputs and not for one that
needs 0.7 × 5 V.

## Programming

- USB-C goes to the RP2354B's own USB (full speed). There is no USB-UART bridge.
- Bootloader: hold BOOT (SW2), press and release RESET (SW1), release BOOT. The board appears as a
  USB drive that takes a `.uf2`. A chip with empty flash goes there by itself.
- BOOT pulls QSPI_SS low through R15 (1k). It is only on the button: both header RESET pins are RUN.
- SWD: test pads `CLK`, `DIO` and `GND` on the top side. Centres in mm from the board's top-left
  corner (the USB end, J2 along the top): (9.0, 4.0), (12.4, 4.0) and (10.7, 5.1).
- Firmware settings: RP2350B (48 GPIO), 12 MHz crystal, 2 MB flash. UART1 on GPIO4 and 5, I2C0 on
  GPIO36 and 37, SPI0 on GPIO17, 19, 20 and 34.
- Chip stepping A2 has erratum RP2350-E9: an input left between logic levels leaks about 120 µA
  and can stick near 2.2 V. Use a pull-down of 8.2 kΩ or less. A3 and A4 are not affected.
  The test program in [`firmware/`](firmware/) prints the stepping.

## Firmware

[`firmware/`](firmware/) is a PlatformIO project with a bring-up test. It builds, but **I have not run it on a board yet**.

    cd firmware
    pio run

- The official `raspberrypi` platform has no RP2350 board, so `platformio.ini` pins a commit of
  [maxgerhardt/platform-raspberrypi](https://github.com/maxgerhardt/platform-raspberrypi) and release 6.5.0 of the
  [arduino-pico](https://github.com/earlephilhower/arduino-pico) core. The first build downloads a few hundred MB.
- First upload: enter the bootloader as above, then copy `.pio/build/nano_2354b/firmware.uf2` to the USB drive, or run
  `pio run -t upload`.
- After that `pio run -t upload` resets the board into the bootloader over USB. If the firmware has hung, use the buttons.
- Use the names `D0` to `D13` and `A0` to `A7`. The core takes a plain number as a GPIO, so `digitalWrite(13, HIGH)`
  drives GPIO13, which is D9.
- `Serial` is USB. `Serial1` is D1 and D0, `Wire` is A4 and A5, `SPI` is D10 to D13, and `Serial2` can use D8 (TX) and D9 (RX).
  `analogRead` works on A0 to A3, A6 and A7, and returns 0 on A4 and A5.

The test blinks LED L, which also toggles D13, and prints the chip stepping and a counter on the USB serial port. Type `?` in
`pio device monitor` for its commands: a pin name such as `D3` holds that header pin high for a meter, `low` and `off` take it
low and release it, and `i2c` scans A4 and A5. Run it with the board out of any carrier.

## Power

- VIN, 7 to 18 V. The buck to +5V is nano-4809's, same circuit and values: U3 (TPS54202H) starts at
  5.9 V and stops at 5.4 V. D4 is an SMAJ18A here, not nano-4809's SMAJ22A, whose clamp could pass
  U3's limit at 21 V. There is no reverse-polarity protection.
- **Plugging in a live supply:** up to 18 V. With about 1 m of cable, the ringing on the ceramic input caps peaks near 19 V
  from 12 V and 28 V from 18 V (my estimate, not measured), against U3's 30 V absolute maximum (TI SLVSDG7A 6.1).
- USB: VBUS through F1 (500 mA PTC) and D2 (Schottky) to +5V. D2 keeps +5V out of VBUS,
  apart from its leakage. A USB-C source that waits for VBUS at 0 V might not start while the board runs from VIN:
  test a C-to-C cable with VIN on.
- The 5V header pin is the +5V rail itself. It is an output on USB or VIN, and a carrier can feed it
  instead. Then U3's high-side body diode puts about 4 V on the VIN pin, which is harmless.
- U4 (AP2112K-3.3, 600 mA) makes +3.3V from +5V for the chip and the 3V3 header pin. Its SOT-23-5
  is 184 °C/W with no copper, so plan on about 250 mA in total: 0.43 W, a rise of 78 °C.
- The chip's own regulator makes 1.1 V with L2, C17 and C18. VREG_AVDD is filtered by R8 and C19,
  ADC_AVDD by R9, C33 and C34.

## Layout

- Four layers: F signals and a GND pour, In1 solid GND, In2 +3.3V, +5V and VIN pours, B signals with +5V, VIN,
  VUSB and GND pours. In1 is cut only under L2 and VREG_LX. Tracks and clearances are 0.15 mm or more; all
  97 vias are 0.5 mm with a 0.3 mm hole.
- The pours join SMD pads solid and through-hole pads through thermal reliefs, so the headers hand-solder.
- U1 is turned so that its analog pins face the analog header, its digital pins D0 to D12 face theirs in
  the same order, and the core regulator faces the free side.
- U1's ground pad has 8 thermal vias in a cross. Its paste is four 1.23 mm windows instead of KiCad's
  nine, so that every via is 0.17 mm or more from paste. Keep the edit when updating footprints.
  bread-infra's `--prefab` check lists these vias as information: they clear the paste.
- Core regulator: RP2350 datasheet 6.3.8, figure 26, turned 90 degrees clockwise. C17, C18, L2, C19 and R8
  are on F with U1. The C17 and C18 grounds and VREG_PGND are an island on F that meets In1 at one point,
  two vias. C19 has its own via, and VREG_FB comes from C18, not under L2.
- C17 and C18 keep KiCad's 0402 footprint name, but their pads are narrowed on the board to 0.46 × 0.55 mm,
  0.57 mm apart (scaled from figure 26), so that VREG_LX passes between them. Keep that edit too.
- L2's marked end is pad 2, on +1V1, by the silkscreen dot. L1, the 5 V buck's inductor, is 8.2 mm
  away, since a stray field upsets the core regulator.
- +3.3V leaves U4 through three vias into In2 and into a pour on F inside U1's ring of pins, which feeds
  the IOVDD pins from the inside. +1V1 goes from C18 to the three DVDD pins on In2, 0.4 mm wide.
- Each IOVDD and DVDD pin has a capacitor on B. C31 is on F for USB_OTP_VDD and QSPI_IOVDD. C22, 4.7 µF, is
  on the DVDD pin away from L2, as the datasheet asks. C29 is the furthest, about 3 mm of copper from pin 60.
- +5V runs from D2 to the buck's output caps on B, round the top of U1, 0.75 mm at its narrowest.
- Buck (TI SLVSDG7A section 10): U3 and its input caps on B, L1 on F over U3's edge. SW reaches L1 through two
  vias; the output caps C13 to C15 are on B beside L1, tied to it by five.
- USB: U2 (ESD) is under J1's contacts and R12 and R13 (27R) are under U1's pins. The pair runs together on In2
  from U2 to U1's edge, then on B, with In1's GND unbroken over all of it. About 21 mm for D+ and 24 mm
  for D-, including the links between J1's and U2's doubled pins; at 12 Mbit/s the difference does not matter.
- Crystal: the parts and values of "Hardware design with RP2350", chapter 4. Do not change them.

## Bill of materials

The schematic is the BOM. Each fitted part carries `Manufacturer`, `MPN` and `LCSC`: a JLC/LCSC
part number when JLC places it, or `hand` when it is soldered by hand (the two pin headers).
`just bom` writes `build/bom.csv`, one row per value, footprint and MPN.

JLC parts sit on both sides, so the order is a two-sided Standard assembly.

## Before ordering

The pre-fab checklist and how to order from JLC are in bread-infra's
[jlc-ordering.md](https://github.com/feastorg/bread-infra/blob/main/docs/jlc-ordering.md#pre-fab-checklist).

- [ ] Pre-fab checklist passed
- [x] JLC placement rows in bread-infra for the six new parts and D4 (v1.21.16): all at 0 degrees, pin 1 confirmed for U1
      and Y1.
- [ ] L2's orientation. Its marked end must sit on +1V1, by the board's silkscreen dot. JLC's footprint for
      C42411119 draws the dot at pad 2, which is +1V1 here, so 0 degrees is right. The alignment tool treats
      L2 as unpolarized and does not check this: check the dot in JLC's placement preview.
- [ ] The stepping of JLC's C39843328. The draft Slice Interface 2 asks for A4 or later, because of erratum
      RP2350-E9. I have not found it stated. The datasheet (appendix C) fixes E9 from A3 on, and A4 changes only the bootrom.

## Development

`just check` runs ERC and DRC (with schematic parity) on the board with kicad-cli and fails on any
error. `hardware/Makefile` is bread-infra's KiBot build, which CI runs.

## References

- [RP2350 datasheet](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf)
- [Hardware design with RP2350](https://datasheets.raspberrypi.com/rp2350/hardware-design-with-rp2350.pdf)
- [nano-4809](https://github.com/feastorg/nano-4809), the source of the format and the power section

## License

Hardware under CERN-OHL-S-2.0, software under GPL-3.0-or-later: see [LICENSING.md](LICENSING.md).
