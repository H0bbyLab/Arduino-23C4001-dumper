/*
 * M27C4001 EPROM Dumper for Arduino Mega 2560
 * 512K x 8-bit = 524288 bytes
 * Output: raw binary via Serial (115200 baud)
 *
 * Wiring:
 *  EPROM /E  (pin 22) -> Arduino pin 49  (Chip Enable,  active LOW)
 *  EPROM /G  (pin 24) -> Arduino pin 50  (Output Enable, active LOW)
 *  EPROM VSS (pin 16) -> GND
 *  EPROM VCC (pin 32) -> 5V
 *  EPROM VPP (pin 1)  -> 5V  (read mode)
 *
 * Address lines:
 *  A0  (pin 12) -> Arduino 22
 *  A1  (pin 11) -> Arduino 23
 *  A2  (pin 10) -> Arduino 24
 *  A3  (pin  9) -> Arduino 25
 *  A4  (pin  8) -> Arduino 26
 *  A5  (pin  7) -> Arduino 27
 *  A6  (pin  6) -> Arduino 28
 *  A7  (pin  5) -> Arduino 29
 *  A8  (pin 27) -> Arduino 30
 *  A9  (pin 26) -> Arduino 31
 *  A10 (pin 23) -> Arduino 32
 *  A11 (pin 25) -> Arduino 33
 *  A12 (pin  4) -> Arduino 34
 *  A13 (pin 28) -> Arduino 35
 *  A14 (pin 29) -> Arduino 36
 *  A15 (pin  3) -> Arduino 37
 *  A16 (pin  2) -> Arduino 38
 *  A17 (pin 31) -> Arduino 39
 *  A18 (pin 30) -> Arduino 40
 *
 * Data lines:
 *  Q0 (pin 13) -> Arduino 41
 *  Q1 (pin 14) -> Arduino 42
 *  Q2 (pin 15) -> Arduino 43
 *  Q3 (pin 17) -> Arduino 44
 *  Q4 (pin 18) -> Arduino 45
 *  Q5 (pin 19) -> Arduino 46
 *  Q6 (pin 20) -> Arduino 47
 *  Q7 (pin 21) -> Arduino 48
 */

// --- Pin Definitions ---
const int ADDR_PINS[19] = {
  22, 23, 24, 25, 26, 27, 28, 29,  // A0–A7
  30, 31, 32, 33, 34, 35, 36, 37,  // A8–A15
  38, 39, 40                         // A16–A18
};

const int DATA_PINS[8] = {
  41, 42, 43, 44, 45, 46, 47, 48   // Q0–Q7
};

const int PIN_CE = 49;  // /E - Chip Enable  (active LOW)
const int PIN_OE = 50;  // /G - Output Enable (active LOW)

const uint32_t EPROM_SIZE = 524288UL;  // 512K bytes

// ---------------------------------------------------

void setAddress(uint32_t addr) {
  for (int i = 0; i < 19; i++) {
    digitalWrite(ADDR_PINS[i], (addr >> i) & 1);
  }
}

uint8_t readByte() {
  uint8_t value = 0;
  for (int i = 0; i < 8; i++) {
    if (digitalRead(DATA_PINS[i])) {
      value |= (1 << i);
    }
  }
  return value;
}

void setup() {
  Serial.begin(115200);

  // Address pins: outputs
  for (int i = 0; i < 19; i++) {
    pinMode(ADDR_PINS[i], OUTPUT);
    digitalWrite(ADDR_PINS[i], LOW);
  }

  // Data pins: inputs
  for (int i = 0; i < 8; i++) {
    pinMode(DATA_PINS[i], INPUT);
  }

  // Control pins
  pinMode(PIN_CE, OUTPUT);
  pinMode(PIN_OE, OUTPUT);
  digitalWrite(PIN_CE, HIGH);  // Deselect
  digitalWrite(PIN_OE, HIGH);  // Disable output

  delay(100);

  // Wait for 'D' from host to start dump
  // (lets you open a capture tool before data starts flowing)
  while (Serial.read() != 'D');

  // Assert CE and OE for the entire read session
  digitalWrite(PIN_CE, LOW);
  digitalWrite(PIN_OE, LOW);
  delayMicroseconds(1);

  // Dump loop — output raw binary bytes
  for (uint32_t addr = 0; addr < EPROM_SIZE; addr++) {
    setAddress(addr);
    delayMicroseconds(1);  // tACC settling time (M27C4001 max 70–120ns, 1µs is safe)
    Serial.write(readByte());
  }

  // Deassert after dump
  digitalWrite(PIN_OE, HIGH);
  digitalWrite(PIN_CE, HIGH);
}

void loop() {
  // Nothing — dump is one-shot in setup()
}