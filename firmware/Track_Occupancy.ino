#define B1_PIN       4    // Block 1 (GND = Clear, Open = Occupied)
#define B2_PIN       5    // Block 2 (GND = Clear, Open = Occupied)
#define TURNOUT_PIN  6    // Turnout (GND = Mainline, Open = Diverted)
#define RGB_PIN      48   // ESP32-S3 Onboard RGB LED Pin

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(B1_PIN, INPUT_PULLUP);
  pinMode(B2_PIN, INPUT_PULLUP);
  pinMode(TURNOUT_PIN, INPUT_PULLUP);

  Serial.println("\n=== ESP32-S3 RAILWAY INTERLOCKING SIMULATOR READY ===");
}

void loop() {
  bool b1_occ  = digitalRead(B1_PIN);
  bool b2_occ  = digitalRead(B2_PIN);
  bool turnout = digitalRead(TURNOUT_PIN);

  Serial.print("B1: ");         Serial.print(b1_occ  ? "OCC(1)" : "CLR(0)");
  Serial.print(" | B2: ");      Serial.print(b2_occ  ? "OCC(1)" : "CLR(0)");
  Serial.print(" | Turnout: "); Serial.print(turnout ? "LOOP(1)" : "MAIN(0)");
  Serial.print("  ==>  SIGNAL S1: ");

  if (turnout || b1_occ) {
    neopixelWrite(RGB_PIN, 50, 0, 0);    // RED (Stop)
    Serial.println("RED [STOP]");
  } else if (b2_occ) {
    neopixelWrite(RGB_PIN, 50, 35, 0);   // YELLOW (Caution)
    Serial.println("YELLOW [CAUTION]");
  } else {
    neopixelWrite(RGB_PIN, 0, 50, 0);    // GREEN (Proceed)
    Serial.println("GREEN [PROCEED]");
  }

  delay(800);
}
