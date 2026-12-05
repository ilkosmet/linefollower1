// ============================================================
//  TESTPROGRAMMA - alle onderdelen apart testen
//  Arduino Nano + DRV8833 + QTR-8A + HM-10 (BLE)
//
//  Open de Serial Monitor (9600 baud) en typ een cijfer:
//    1 = LED's      2 = knoppen     3 = sensoren
//    4 = motoren    5 = Bluetooth
// ============================================================

#include <SoftwareSerial.h>

// ---------- Pinnen ----------
const int A_IN1 = 10, A_IN2 = 9;    // motor A (links)
const int B_IN3 = 6,  B_IN4 = 5;    // motor B (rechts)
const int LED1 = 7, LED2 = 8;
const int KNOP_START = 2;           // verst van de Nano
const int KNOP_KAL   = 3;           // dichtst bij de Nano
const int IR_PIN = 4;               // LEDON van de QTR - als ingang (veilig)
const int sensorPin[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

SoftwareSerial bt(11, 12);          // RX <- HM-10 TXD, TX -> 1K/2K -> HM-10 RXD

// ---------- Instellingen ----------
const int RICHTING_A = -1;          // motoren zijn omgekeerd aangesloten
const int RICHTING_B = -1;
const int TEST_SNELHEID = 120;
const int SENSOR_TRAAGHEID = 300;   // ms tussen twee regels sensorwaarden

// ---------- Hulpfuncties ----------
void zetMotor(int pinX, int pinY, int s) {
  s = constrain(s, -255, 255);
  if (s > 0)      { analogWrite(pinX, s);  digitalWrite(pinY, LOW); }
  else if (s < 0) { digitalWrite(pinX, LOW); analogWrite(pinY, -s); }
  else            { digitalWrite(pinX, LOW); digitalWrite(pinY, LOW); }
}
void links(int s)  { zetMotor(A_IN1, A_IN2, s * RICHTING_A); }
void rechts(int s) { zetMotor(B_IN3, B_IN4, s * RICHTING_B); }
void stopAlles()   { links(0); rechts(0); }

// stopt een test als je iets typt in de Serial Monitor
bool stopGevraagd() {
  if (Serial.available()) {
    delay(20);
    while (Serial.available()) Serial.read();
    return true;
  }
  return false;
}

void toonMenu() {
  Serial.println();
  Serial.println(F("===== TESTMENU ====="));
  Serial.println(F("1 = LED's"));
  Serial.println(F("2 = knoppen"));
  Serial.println(F("3 = sensoren"));
  Serial.println(F("4 = motoren"));
  Serial.println(F("5 = Bluetooth"));
  Serial.println(F("Typ een cijfer en druk op Enter."));
}

// ---------- Test 1: LED's ----------
void testLeds() {
  Serial.println(F("LED1 en LED2 knipperen om beurt (5x)."));
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED1, HIGH); digitalWrite(LED2, LOW);  delay(400);
    digitalWrite(LED1, LOW);  digitalWrite(LED2, HIGH); delay(400);
  }
  digitalWrite(LED2, LOW);
  Serial.println(F("Klaar."));
}

// ---------- Test 2: knoppen ----------
void testKnoppen() {
  Serial.println(F("Druk op de knoppen. Typ iets + Enter om te stoppen."));
  bool vorigeStart = HIGH, vorigeKal = HIGH;
  while (!stopGevraagd()) {
    bool start = digitalRead(KNOP_START);
    bool kal   = digitalRead(KNOP_KAL);
    if (start == LOW && vorigeStart == HIGH) Serial.println(F("START-knop (D2) ingedrukt"));
    if (kal   == LOW && vorigeKal   == HIGH) Serial.println(F("KALIBREER-knop (D3) ingedrukt"));
    digitalWrite(LED1, start == LOW);
    digitalWrite(LED2, kal == LOW);
    vorigeStart = start; vorigeKal = kal;
    delay(20);
  }
  digitalWrite(LED1, LOW); digitalWrite(LED2, LOW);
  Serial.println(F("Klaar."));
}

// ---------- Test 3: sensoren ----------
void testSensoren() {
  Serial.println(F("Sensorwaarden S1..S8 (laag = wit, hoog = zwart)."));
  Serial.println(F("Beweeg de sensor over de lijn. Typ iets + Enter om te stoppen."));
  while (!stopGevraagd()) {
    for (int i = 0; i < 8; i++) {
      Serial.print(analogRead(sensorPin[i]));
      Serial.print('\t');
    }
    Serial.println();
    delay(SENSOR_TRAAGHEID);
  }
  Serial.println(F("Klaar."));
}

// ---------- Test 4: motoren ----------
void testMotoren() {
  Serial.println(F("LET OP: zet de robot met de wielen van de tafel!"));
  delay(2000);
  Serial.println(F("Linker motor vooruit"));   links(TEST_SNELHEID);   delay(1000); stopAlles(); delay(500);
  Serial.println(F("Linker motor achteruit")); links(-TEST_SNELHEID);  delay(1000); stopAlles(); delay(500);
  Serial.println(F("Rechter motor vooruit"));  rechts(TEST_SNELHEID);  delay(1000); stopAlles(); delay(500);
  Serial.println(F("Rechter motor achteruit"));rechts(-TEST_SNELHEID); delay(1000); stopAlles(); delay(500);
  Serial.println(F("Beide vooruit"));
  links(TEST_SNELHEID); rechts(TEST_SNELHEID); delay(1000); stopAlles(); delay(500);
  Serial.println(F("Beide achteruit"));
  links(-TEST_SNELHEID); rechts(-TEST_SNELHEID); delay(1000); stopAlles();
  Serial.println(F("Klaar."));
}

// ---------- Test 5: Bluetooth ----------
void testBluetooth() {
  Serial.println(F("Verbind met de HM-10 (bv. app LightBlue)."));
  Serial.println(F("Tekst van de gsm verschijnt hier, tekst van hier gaat naar de gsm."));
  Serial.println(F("Typ 'q' + Enter om te stoppen."));
  bt.println(F("Hallo van de lijnvolger!"));
  while (true) {
    while (bt.available()) Serial.write(bt.read());
    if (Serial.available()) {
      char c = Serial.read();
      if (c == 'q') {
        delay(20);
        while (Serial.available()) Serial.read();
        break;
      }
      bt.write(c);
    }
  }
  Serial.println(F("Klaar."));
}

// ============================================================
void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(A_IN1, OUTPUT); pinMode(A_IN2, OUTPUT);
  pinMode(B_IN3, OUTPUT); pinMode(B_IN4, OUTPUT);
  pinMode(LED1, OUTPUT);  pinMode(LED2, OUTPUT);
  pinMode(KNOP_START, INPUT_PULLUP);
  pinMode(KNOP_KAL, INPUT_PULLUP);
  stopAlles();

  Serial.begin(9600);
  bt.begin(9600);
  toonMenu();
}

void loop() {
  if (!Serial.available()) return;

  char keuze = Serial.read();
  delay(20);
  while (Serial.available()) Serial.read();   // Enter wegwerken

  switch (keuze) {
    case '1': testLeds();      break;
    case '2': testKnoppen();   break;
    case '3': testSensoren();  break;
    case '4': testMotoren();   break;
    case '5': testBluetooth(); break;
    default:  return;
  }
  toonMenu();
}
