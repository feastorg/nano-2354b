// Bring-up test for nano-2354b. Use it with nothing plugged into the headers.
//
// LED L (D13) blinks from the start. No other header pin is driven until a
// command asks for it.

#include <Arduino.h>
#include <Wire.h>

struct HeaderPin {
  char name[4];
  uint8_t gpio;
};

const HeaderPin headerPins[] = {
    {"D0", D0},   {"D1", D1},   {"D2", D2},   {"D3", D3},   {"D4", D4},
    {"D5", D5},   {"D6", D6},   {"D7", D7},   {"D8", D8},   {"D9", D9},
    {"D10", D10}, {"D11", D11}, {"D12", D12}, {"D13", D13}, {"A0", A0},
    {"A1", A1},   {"A2", A2},   {"A3", A3},   {"A4", A4},   {"A5", A5},
    {"A6", A6},   {"A7", A7},
};

struct RefusedPin {
  const char *name;
  const char *why;
};

const RefusedPin refusedPins[] = {
    {"RESET", "it is the chip's RUN pin, and driving it low resets the board"},
    {"AREF", "it is the 3.3 V ADC supply through 10k, not a GPIO"},
    {"3V3", "it is a supply rail"},
    {"5V", "it is a supply rail"},
    {"VIN", "it is a supply rail"},
    {"GND", "it is ground"},
};

const HeaderPin *driven = nullptr;
char line[16];
size_t lineLength = 0;

// Back to the pad's reset state: input buffer off, pull-down on. With the
// buffer off, erratum E9 on stepping A2 cannot hold the pin near 2.2 V.
void park(uint8_t gpio) {
  gpio_set_dir(gpio, false);
  gpio_set_function(gpio, GPIO_FUNC_NULL);
  gpio_pull_down(gpio);
  gpio_set_input_enabled(gpio, false);
}

void releaseDriven() {
  if (driven) park(driven->gpio);
  driven = nullptr;
  pinMode(LED_BUILTIN, OUTPUT);
}

void printChip() {
  // RP2350 datasheet, appendix C: REVISION is 2 on A2 and 3 on both A3 and A4.
  // The bootrom version tells A3 from A4.
  uint8_t revision = rp2350_chip_version();
  uint8_t bootrom = rp2350_rom_version();
  Serial.printf("chip revision %u, bootrom %u: ", revision, bootrom);
  if (revision == 2) {
    Serial.println("stepping A2");
    Serial.println("WARNING: A2 has erratum RP2350-E9. A floating input, or one on the");
    Serial.println("internal pull-down, can stick near 2.2 V. Use 8.2k or less to GND.");
  } else if (revision == 3 && (bootrom == 3 || bootrom == 4)) {
    Serial.printf("stepping A%u, erratum RP2350-E9 is fixed\n", bootrom);
  } else {
    Serial.println("stepping not known to this program, check for erratum RP2350-E9");
  }
}

void printHelp() {
  Serial.println("\nnano-2354b bring-up test");
  printChip();
  Serial.println("Unplug the board from any carrier before driving pins.");
  Serial.println("  D0..D13, A0..A7   hold that pin high (3.3 V), release the last one");
  Serial.println("  low               take the held pin low");
  Serial.println("  off               release the pin");
  Serial.println("  i2c               scan I2C on A4 and A5");
  Serial.println("  ?                 this text");
}

void scanI2C() {
  releaseDriven();
  Wire.begin();
  delay(1);
  if (!digitalRead(SDA) || !digitalRead(SCL)) {
    Serial.println("i2c: SDA or SCL is stuck low, not scanning");
  } else {
    int found = 0;
    for (uint8_t address = 0x08; address < 0x78; address++) {
      Wire.beginTransmission(address);
      if (Wire.endTransmission() == 0) {
        Serial.printf("i2c: device at 0x%02X\n", address);
        found++;
      }
    }
    Serial.printf("i2c: %d found\n", found);
  }
  Wire.end();
  park(SDA);
  park(SCL);
}

void run(const char *command) {
  if (!strcasecmp(command, "?")) return printHelp();
  if (!strcasecmp(command, "i2c")) return scanI2C();
  if (!strcasecmp(command, "off")) {
    releaseDriven();
    Serial.println("released");
    return;
  }
  if (!strcasecmp(command, "low")) {
    if (!driven) {
      Serial.println("no pin is held");
      return;
    }
    digitalWrite(driven->gpio, LOW);
    Serial.printf("%s (GPIO%u) low\n", driven->name, driven->gpio);
    return;
  }
  for (const HeaderPin &pin : headerPins) {
    if (strcasecmp(command, pin.name)) continue;
    releaseDriven();
    driven = &pin;
    // 2 mA drive, the weakest, in case the pin is shorted
    pinMode(pin.gpio, OUTPUT_2MA);
    digitalWrite(pin.gpio, HIGH);
    Serial.printf("%s (GPIO%u) high\n", pin.name, pin.gpio);
    return;
  }
  for (const RefusedPin &pin : refusedPins) {
    if (strcasecmp(command, pin.name)) continue;
    Serial.printf("refused: %s, %s\n", pin.name, pin.why);
    return;
  }
  Serial.println("unknown command, ? for help");
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  static bool connected = false;
  static uint32_t lastBlink = 0;
  static uint32_t seconds = 0;

  if (Serial && !connected) printHelp();
  connected = Serial;

  if (millis() - lastBlink >= 500) {
    lastBlink += 500;
    static bool on = false;
    on = !on;
    if (!driven || driven->gpio != LED_BUILTIN) digitalWrite(LED_BUILTIN, on);
    if (on && ++seconds % 5 == 0) Serial.printf("up %lu s\n", (unsigned long)seconds);
  }

  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r' || c == '\n') {
      line[lineLength] = 0;
      if (lineLength) run(line);
      lineLength = 0;
    } else if (lineLength < sizeof(line) - 1) {
      line[lineLength++] = c;
    }
  }
}
