// ============================================================
//  LIJNVOLGER - PD-regeling + Bluetooth + drukknoppen
//  Arduino Nano + DRV8833 + QTR-8A + HM-10 (BLE)
// ============================================================

#include <SoftwareSerial.h>
#include <EEPROM.h>

// ---------- Pinnen ----------
const int A_IN1 = 10, A_IN2 = 9;    // motor A (links)
const int B_IN3 = 6,  B_IN4 = 5;    // motor B (rechts)
const int LED1 = 7, LED2 = 8;
const int KNOP_START = 2;           // start/stop-knop (INT0), verst van de Nano
const int KNOP_KAL   = 3;           // kalibreerknop, dichtst bij de Nano
const int IR_PIN = 4;               // LEDON van de QTR - als ingang (veilig)
const int sensorPin[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

SoftwareSerial bt(11, 12);          // RX <- HM-10 TXD, TX -> 1K/2K -> HM-10 RXD

// ---------- Vaste instellingen (bepaald tijdens het testen) ----------
const int RICHTING_A     = -1;      // motoren zijn omgekeerd aangesloten
const int RICHTING_B     = -1;
const int STUUR_RICHTING = -1;

const unsigned long MAX_KWIJT       = 800;  // ms zonder lijn -> stop
const unsigned long MAX_ALLES_ZWART = 300;  // ms alles zwart  -> stop
const unsigned long DEBUG_INTERVAL  = 200;  // ms tussen debug-regels
const int EEPROM_MAGIC = 0x4C46;            // "LF": EEPROM bevat geldige data

// ---------- Parameters (bewaard in EEPROM) ----------
struct Parameters {
  int magic;
  unsigned long cycle;   // regeltijd in microseconden
  int power;             // basissnelheid 0..255
  float diff;            // 0..1: hoeveel trager in bochten (0 = nooit trager)
  float kp, ki, kd;
  bool debug;
  int wit[8];            // kalibratie: waarde per sensor op wit
  int zwart[8];          // kalibratie: waarde per sensor op zwart
};
Parameters par;

// ---------- Toestand ----------
bool rijden = false;
bool veiligheidsStop = false;
int laatstePositie = 3500;
int vorigeFout = 0;
long integraal = 0;
bool lijnGezien = false;
bool allesZwart = false;
unsigned long laatstLijnGezien = 0;
unsigned long beginAllesZwart = 0;
unsigned long laatsteCyclus = 0;
unsigned long laatsteDebug = 0;

// waarden van de laatste regelstap (voor debug)
int dbgPositie = 0, dbgFout = 0, dbgCorrectie = 0, dbgLinks = 0, dbgRechts = 0;

// start/stop-knop (interrupt)
volatile bool knopGedrukt = false;
volatile unsigned long laatsteDruk = 0;

// kalibreerknop: 1e druk = wit, 2e druk = zwart, ...
bool volgendeIsWit = true;
bool vorigeKalKnop = HIGH;
unsigned long laatsteKalDruk = 0;

// commando-buffers
String bufBt = "", bufUsb = "";
unsigned long laatsteTekenBt = 0, laatsteTekenUsb = 0;

// ============================================================
//  EEPROM
// ============================================================
void standaardWaarden() {
  par.magic = EEPROM_MAGIC;
  par.cycle = 5000;      // 5 ms, zoals in de geteste PD-versie
  par.power = 90;
  par.diff  = 0.0;
  par.kp    = 0.035;
  par.ki    = 0.0;
  par.kd    = 0.3;
  par.debug = false;
  for (int i = 0; i < 8; i++) { par.wit[i] = 40; par.zwart[i] = 650; }
}

void bewaar() { EEPROM.put(0, par); }

void laad() {
  EEPROM.get(0, par);
  if (par.magic != EEPROM_MAGIC) {   // eerste keer of ongeldige data
    standaardWaarden();
    bewaar();
  }
}

// ============================================================
//  MOTOREN
// ============================================================
void zetMotor(int pinX, int pinY, int s) {
  s = constrain(s, -255, 255);
  if (s > 0)      { analogWrite(pinX, s);  digitalWrite(pinY, LOW); }
  else if (s < 0) { digitalWrite(pinX, LOW); analogWrite(pinY, -s); }
  else            { digitalWrite(pinX, LOW); digitalWrite(pinY, LOW); }
}
void links(int s)  { zetMotor(A_IN1, A_IN2, s * RICHTING_A); }
void rechts(int s) { zetMotor(B_IN3, B_IN4, s * RICHTING_B); }
void stopAlles()   { links(0); rechts(0); }

// ============================================================
//  SENSOREN
// ============================================================
// 0 = lijn onder S1, 3500 = midden, 7000 = lijn onder S8
int leesPositie() {
  long som = 0, gewogen = 0;
  int aantalZwart = 0;
  lijnGezien = false;

  for (int i = 0; i < 8; i++) {
    int v = analogRead(sensorPin[i]);
    int bereik = par.zwart[i] - par.wit[i];
    if (bereik < 1) bereik = 1;
    long n = constrain((long)(v - par.wit[i]) * 1000 / bereik, 0, 1000);  // 0 = wit, 1000 = zwart
    if (n > 300) { lijnGezien = true; aantalZwart++; }
    if (n > 100) { gewogen += n * (long)i * 1000; som += n; }
  }

  allesZwart = (aantalZwart >= 7);
  if (!lijnGezien) return (laatstePositie < 3500) ? 0 : 7000;   // lijn kwijt: zoeken
  laatstePositie = gewogen / som;
  return laatstePositie;
}

int gemiddeldeSensor(int i) {
  long som = 0;
  for (int k = 0; k < 20; k++) { som += analogRead(sensorPin[i]); delay(2); }
  return som / 20;
}

// ============================================================
//  START / STOP
// ============================================================
void startRijden() {
  integraal = 0;
  vorigeFout = 0;
  veiligheidsStop = false;
  laatstLijnGezien = millis();
  beginAllesZwart = 0;
  rijden = true;
}

void stopRijden() {
  rijden = false;
  stopAlles();
}

void knopISR() {
  unsigned long nu = millis();
  if (nu - laatsteDruk > 250) {      // ontdenderen
    knopGedrukt = true;
    laatsteDruk = nu;
  }
}

// ============================================================
//  KALIBREREN
// ============================================================
void kalibreer(bool wit, Stream &uit) {
  for (int i = 0; i < 8; i++) {
    int v = gemiddeldeSensor(i);
    if (wit) par.wit[i] = v; else par.zwart[i] = v;
    uit.print(v); uit.print(' ');
  }
  uit.println();
  bewaar();
  uit.println(wit ? F("wit gekalibreerd") : F("zwart gekalibreerd"));
}

// Kalibreerknop (enkel als de robot stilstaat):
// robot met de sensor op wit -> druk  (LED1 licht kort op)
// robot met de sensor op zwart -> druk (LED2 licht kort op)
void controleerKalKnop() {
  bool knop = digitalRead(KNOP_KAL);
  if (knop == LOW && vorigeKalKnop == HIGH && millis() - laatsteKalDruk > 250) {
    laatsteKalDruk = millis();
    int led = volgendeIsWit ? LED1 : LED2;
    digitalWrite(led, HIGH);
    kalibreer(volgendeIsWit, bt);
    delay(300);
    digitalWrite(led, LOW);
    volgendeIsWit = !volgendeIsWit;
  }
  vorigeKalKnop = knop;
}

// ============================================================
//  COMMANDO'S
// ============================================================
void toonParameters(Stream &uit) {
  uit.print(F("cycle="));  uit.print(par.cycle);
  uit.print(F(" power=")); uit.print(par.power);
  uit.print(F(" diff="));  uit.print(par.diff, 2);
  uit.print(F(" kp="));    uit.print(par.kp, 3);
  uit.print(F(" ki="));    uit.print(par.ki, 4);
  uit.print(F(" kd="));    uit.print(par.kd, 3);
  uit.print(F(" debug=")); uit.println(par.debug ? F("on") : F("off"));
}

void verwerkCommando(String cmd, Stream &uit) {
  cmd.trim();
  cmd.toLowerCase();
  if (cmd.length() == 0) return;

  if (cmd == "start")          { startRijden(); uit.println(F("start")); }
  else if (cmd == "stop")      { stopRijden();  uit.println(F("stop")); }
  else if (cmd == "debug on")  { par.debug = true;  bewaar(); uit.println(F("debug on")); }
  else if (cmd == "debug off") { par.debug = false; bewaar(); uit.println(F("debug off")); }
  else if (cmd == "params")    { toonParameters(uit); }
  else if (cmd == "reset")     { standaardWaarden(); bewaar(); uit.println(F("standaardwaarden")); toonParameters(uit); }

  else if (cmd == "calibrate white") { kalibreer(true, uit); }
  else if (cmd == "calibrate black") { kalibreer(false, uit); }

  else if (cmd.startsWith("set ")) {
    String rest = cmd.substring(4);
    int spatie = rest.indexOf(' ');
    if (spatie < 0) { uit.println(F("gebruik: set [naam] [waarde]")); return; }
    String naam = rest.substring(0, spatie);
    float w = rest.substring(spatie + 1).toFloat();

    if      (naam == "cycle") par.cycle = (unsigned long)max(w, 1000.0f);
    else if (naam == "power") par.power = constrain((int)w, 0, 255);
    else if (naam == "diff")  par.diff  = constrain(w, 0.0, 1.0);
    else if (naam == "kp")    par.kp    = max(w, 0.0f);
    else if (naam == "ki")    par.ki    = max(w, 0.0f);
    else if (naam == "kd")    par.kd    = max(w, 0.0f);
    else { uit.print(F("onbekende parameter: ")); uit.println(naam); return; }

    bewaar();
    toonParameters(uit);
  }
  else {
    uit.print(F("onbekend commando: ")); uit.println(cmd);
  }
}

// Leest tekens van Bluetooth of USB. Een commando eindigt met Enter,
// of na 100 ms stilte (sommige BLE-apps sturen geen Enter mee).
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
//  REGELING (1 stap)
// ============================================================
void regelStap() {
  unsigned long nu = millis();
  int positie = leesPositie();

  // ---- veiligheid ----
  if (lijnGezien) laatstLijnGezien = nu;
  if (nu - laatstLijnGezien > MAX_KWIJT) {
    stopRijden(); veiligheidsStop = true;
    bt.println(F("STOP: lijn kwijt"));
    return;
  }
  if (allesZwart) {
    if (beginAllesZwart == 0) beginAllesZwart = nu;
    if (nu - beginAllesZwart > MAX_ALLES_ZWART) {
      stopRijden(); veiligheidsStop = true;
      bt.println(F("STOP: alles zwart"));
      return;
    }
  } else {
    beginAllesZwart = 0;
  }

  // ---- PID ----
  int fout = (positie - 3500) * STUUR_RICHTING;
  integraal = constrain(integraal + fout, -200000L, 200000L);
  int correctie = par.kp * fout + par.ki * integraal + par.kd * (fout - vorigeFout);
  vorigeFout = fout;

  // ---- trager in bochten (diff = 0: altijd volle power) ----
  int basis = par.power * (1.0 - par.diff * abs(fout) / 3500.0);

  int l = basis + correctie;
  int r = basis - correctie;
  links(l);
  rechts(r);

  digitalWrite(LED1, positie < 3000);   // lijn aan de S1-kant
  dbgPositie = positie; dbgFout = fout; dbgCorrectie = correctie;
  dbgLinks = l; dbgRechts = r;
}

// ============================================================
//  SETUP & LOOP
// ============================================================
void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(A_IN1, OUTPUT); pinMode(A_IN2, OUTPUT);
  pinMode(B_IN3, OUTPUT); pinMode(B_IN4, OUTPUT);
  pinMode(LED1, OUTPUT);  pinMode(LED2, OUTPUT);
  pinMode(KNOP_START, INPUT_PULLUP);
  pinMode(KNOP_KAL, INPUT_PULLUP);
  stopAlles();

  attachInterrupt(digitalPinToInterrupt(KNOP_START), knopISR, FALLING);

  Serial.begin(9600);
  bt.begin(9600);
  laad();

  Serial.println(F("Lijnvolger klaar. Stuur 'start' of druk op de knop."));
  bt.println(F("Lijnvolger klaar. Stuur 'start' of druk op de knop."));
  toonParameters(bt);
}

void loop() {
  // ---- commando's ----
  leesInvoer(bt, bufBt, laatsteTekenBt);
  leesInvoer(Serial, bufUsb, laatsteTekenUsb);

  // ---- start/stop-knop ----
  if (knopGedrukt) {
    knopGedrukt = false;
    if (rijden) stopRijden(); else startRijden();
  }

  // ---- niet aan het rijden ----
  if (!rijden) {
    stopAlles();
    controleerKalKnop();
    if (veiligheidsStop) {                 // beide LED's knipperen
      bool aan = (millis() / 250) % 2;
      digitalWrite(LED1, aan);
      digitalWrite(LED2, aan);
    } else {
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
    }
    return;
  }
  digitalWrite(LED2, HIGH);                // LED2 = rijdt

  // ---- vaste regeltijd ----
  unsigned long nuUs = micros();
  if (nuUs - laatsteCyclus < par.cycle) return;
  laatsteCyclus = nuUs;

  regelStap();

  // ---- debug (vertraagt de lus wat, enkel gebruiken tijdens afstellen) ----
  if (par.debug && rijden && millis() - laatsteDebug > DEBUG_INTERVAL) {
    laatsteDebug = millis();
    bt.print(F("pos="));   bt.print(dbgPositie);
    bt.print(F(" err="));  bt.print(dbgFout);
    bt.print(F(" corr=")); bt.print(dbgCorrectie);
    bt.print(F(" L="));    bt.print(dbgLinks);
    bt.print(F(" R="));    bt.println(dbgRechts);
  }
}
