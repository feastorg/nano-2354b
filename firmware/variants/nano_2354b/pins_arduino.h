#pragma once

#include <stdint.h>

// nano-2354b, RP2354B. See the pin map in the README.
//
// This core takes a plain number as a GPIO: digitalWrite(13, HIGH) drives
// GPIO13, which is D9. Use the names below.

// 0 selects the RP2350B: 48 GPIO, ADC on GPIO40 to 47
#define PICO_RP2350A 0

static const uint8_t D0 = 5;
static const uint8_t D1 = 4;
static const uint8_t D2 = 6;
static const uint8_t D3 = 7;
static const uint8_t D4 = 8;
static const uint8_t D5 = 9;
static const uint8_t D6 = 10;
static const uint8_t D7 = 11;
static const uint8_t D8 = 12;
static const uint8_t D9 = 13;
static const uint8_t D10 = 17;
static const uint8_t D11 = 19;
static const uint8_t D12 = 20;
static const uint8_t D13 = 34;

// A4 and A5 have no ADC: analogRead() returns 0 there
static const uint8_t A0 = 40;
static const uint8_t A1 = 41;
static const uint8_t A2 = 42;
static const uint8_t A3 = 43;
static const uint8_t A4 = 36;
static const uint8_t A5 = 37;
static const uint8_t A6 = 46;
static const uint8_t A7 = 47;

// LED L, active high, shared with SCK
#define PIN_LED (34u)
#define LED_BUILTIN PIN_LED

// D0 and D1 are UART1, so Serial1 is UART1 here
#define __SERIAL1_DEVICE uart1
#define PIN_SERIAL1_TX (4u)
#define PIN_SERIAL1_RX (5u)

// The core always builds a Serial2. UART0 reaches D8 and D9.
#define __SERIAL2_DEVICE uart0
#define PIN_SERIAL2_TX (12u)
#define PIN_SERIAL2_RX (13u)

#define PIN_SPI0_MISO (20u)
#define PIN_SPI0_MOSI (19u)
#define PIN_SPI0_SCK (34u)
#define PIN_SPI0_SS (17u)

#define PIN_WIRE0_SDA (36u)
#define PIN_WIRE0_SCL (37u)

#define SERIAL_HOWMANY (3u)
#define SPI_HOWMANY (1u)
#define WIRE_HOWMANY (1u)
#define WIRE_INTERFACES_COUNT (WIRE_HOWMANY)

#define PINS_COUNT (48u)
#define NUM_DIGITAL_PINS (48u)
#define NUM_ANALOG_INPUTS (8u)
#define NUM_ANALOG_OUTPUTS (0u)
#define ADC_RESOLUTION (12u)

static const uint8_t SS = PIN_SPI0_SS;
static const uint8_t MOSI = PIN_SPI0_MOSI;
static const uint8_t MISO = PIN_SPI0_MISO;
static const uint8_t SCK = PIN_SPI0_SCK;
static const uint8_t SDA = PIN_WIRE0_SDA;
static const uint8_t SCL = PIN_WIRE0_SCL;
