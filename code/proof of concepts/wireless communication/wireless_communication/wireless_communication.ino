// ============================================================
//  PROOF OF CONCEPT - Draadloze communicatie (HM-10, BLE)
//  Duplex: smartphone <-> Arduino Nano <-> laptop (Serial Monitor)
// ============================================================

#include <SoftwareSerial.h>

SoftwareSerial bt(11, 12);          // RX <- HM-10 TXD, TX -> 1K/2K -> HM-10 RXD
const int LED1 = 7;

String buf = "";
unsigned long laatsteTeken = 0;

void verwerk(String cmd) {
  cmd.trim();
  cmd.toLowerCase();
  Serial.print(F("ontvangen via BT: ")); Serial.println(cmd);

  if (cmd == "led on")       { digitalWrite(LED1, HIGH); bt.println(F("LED1 aan")); }
  else if (cmd == "led off") { digitalWrite(LED1, LOW);  bt.println(F("LED1 uit")); }
  else                       { bt.print(F("echo: ")); bt.println(cmd); }
}

void setup() {
  pinMode(LED1, OUTPUT);
  Serial.begin(9600);
  bt.begin(9600);                   // standaard baudrate van de HM-10
  Serial.println(F("Klaar. Tekst die je hier typt gaat naar de smartphone."));
  bt.println(F("Hallo van de lijnvolger! Stuur 'led on' of 'led off'."));
}

void loop() {
  // smartphone -> Arduino
  while (bt.available()) {
    char c = bt.read();
    if (c == '\n' || c == '\r') {
      if (buf.length() > 0) { verwerk(buf); buf = ""; }
    } else {
      buf += c;
      laatsteTeken = millis();
    }
  }
  // LightBlue stuurt geen Enter mee: na 100 ms stilte is het bericht compleet
  if (buf.length() > 0 && millis() - laatsteTeken > 100) {
    verwerk(buf);
    buf = "";
  }

  // laptop (Serial Monitor) -> smartphone
  while (Serial.available()) bt.write(Serial.read());
}
