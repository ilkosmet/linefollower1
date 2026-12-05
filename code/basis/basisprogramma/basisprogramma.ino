// ============================================================
//  BASISPROGRAMMA - skelet van de lijnvolger (zonder lijnvolgen)
//  Arduino Nano + HM-10 (BLE)
// ============================================================

#include <SoftwareSerial.h>
#include <EEPROM.h>

// ---------- Pinnen ----------
const int LED1 = 7, LED2 = 8;
const int KNOP_START = 2;           // start/stop-knop (INT0)
SoftwareSerial bt(11, 12);          // RX <- HM-10 TXD, TX -> 1K/2K -> HM-10 RXD

const int EEPROM_MAGIC = 0x4C42;    // EEPROM bevat geldige data

// ---------- Parameters (bewaard in EEPROM) ----------
struct Parameters {
  int magic;
  unsigned long cycle;   // cyclustijd in microseconden
  bool debug;
};
Parameters par;

// ---------- Toestand ----------
bool running = false;
unsigned long laatsteCyclus = 0;
unsigned long laatsteDebug = 0;
unsigned long aantalCycli = 0;

volatile bool knopGedrukt = false;
volatile unsigned long laatsteDruk = 0;

String bufBt = "", bufUsb = "";
unsigned long laatsteTekenBt = 0, laatsteTekenUsb = 0;

// ============================================================
//  EEPROM
// ============================================================
void standaardWaarden() {
  par.magic = EEPROM_MAGIC;
  par.cycle = 500000;    // 0,5 s -> LED1 knippert 1x per seconde
  par.debug = false;
}

void bewaar() { EEPROM.put(0, par); }

void laad() {
  EEPROM.get(0, par);
  if (par.magic != EEPROM_MAGIC) { standaardWaarden(); bewaar(); }
}

// ============================================================
//  START / STOP (interrupt)
// ============================================================
void knopISR() {
  unsigned long nu = millis();
  if (nu - laatsteDruk > 250) {      // ontdenderen
    knopGedrukt = true;
    laatsteDruk = nu;
  }
}

// ============================================================
//  COMMANDO'S
// ============================================================
void toonParameters(Stream &uit) {
  uit.print(F("cycle="));   uit.print(par.cycle);
  uit.print(F(" debug="));  uit.print(par.debug ? F("on") : F("off"));
  uit.print(F(" status=")); uit.println(running ? F("start") : F("stop"));
}

void verwerkCommando(String cmd, Stream &uit) {
  cmd.trim();
  cmd.toLowerCase();
  if (cmd.length() == 0) return;

  if (cmd == "start")          { running = true;  uit.println(F("start")); }
  else if (cmd == "stop")      { running = false; uit.println(F("stop")); }
  else if (cmd == "debug on")  { par.debug = true;  bewaar(); uit.println(F("debug on")); }
  else if (cmd == "debug off") { par.debug = false; bewaar(); uit.println(F("debug off")); }
  else if (cmd == "params")    { toonParameters(uit); }
  else if (cmd == "reset")     { standaardWaarden(); bewaar(); toonParameters(uit); }
  else if (cmd.startsWith("set cycle ")) {
    long w = cmd.substring(10).toInt();
    if (w < 1000) w = 1000;
    par.cycle = w;
    bewaar();
    toonParameters(uit);
  }
  else { uit.print(F("onbekend commando: ")); uit.println(cmd); }
}

// Een commando eindigt met Enter, of na 100 ms stilte (LightBlue stuurt geen Enter)
void leesInvoer(Stream &s, String &buf, unsigned long &laatsteTeken) {
  while (s.available()) {
    char c = s.read();
    if (c == '\n' || c == '\r') {
      if (buf.length() > 0) { verwerkCommando(buf, s); buf = ""; }
    } else if (buf.length() < 40) {
      buf += c;
      laatsteTeken = millis();
    }
  }
  if (buf.length() > 0 && millis() - laatsteTeken > 100) {
    verwerkCommando(buf, s);
    buf = "";
  }
}

// ============================================================
//  SETUP & LOOP
// ============================================================
void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(KNOP_START, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(KNOP_START), knopISR, FALLING);

  Serial.begin(9600);
  bt.begin(9600);
  laad();

  Serial.println(F("Basisprogramma klaar."));
  bt.println(F("Basisprogramma klaar."));
  toonParameters(bt);
}

void loop() {
  // ---- commando's via Bluetooth en USB ----
  leesInvoer(bt, bufBt, laatsteTekenBt);
  leesInvoer(Serial, bufUsb, laatsteTekenUsb);

  // ---- start/stop-knop ----
  if (knopGedrukt) {
    knopGedrukt = false;
    running = !running;
    bt.println(running ? F("start (knop)") : F("stop (knop)"));
  }

  digitalWrite(LED2, running);     // LED2 = gestart

  // ---- vaste cyclustijd ----
  unsigned long nu = micros();
  if (nu - laatsteCyclus < par.cycle) return;
  laatsteCyclus = nu;
  aantalCycli++;

  // ---- hier komt in de finale code de regeling (sensoren -> PID -> motoren) ----
  if (running) digitalWrite(LED1, !digitalRead(LED1));   // knipperen op de cyclustijd
  else         digitalWrite(LED1, LOW);

  // ---- debug: aantal cycli per seconde ----
  if (par.debug && millis() - laatsteDebug >= 1000) {
    laatsteDebug = millis();
    bt.print(F("cycli/s: ")); bt.println(aantalCycli);
    aantalCycli = 0;
  }
}
