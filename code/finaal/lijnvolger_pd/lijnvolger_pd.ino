// ============================================================
//  LIJNVOLGER - PD-regeling + veiligheidsstop (GETESTE RIJVERSIE)
//  Arduino Nano + DRV8833 + QTR-8A
//
//  Batterij aan -> 3 s wachten (LED1 knippert) -> rijden
//  Lijn te lang kwijt of alles zwart -> STOP (beide LED's knipperen)
//  Getest: 3 rondes op parcours van 4018 mm, gemiddeld ca. 0,66 m/s
// ============================================================

// ---------- AFSTELLEN  ----------
const int   SNELHEID = 90;     // telkens +10 proberen
const float Kp       = 0.035;  // hoe hard bijsturen
const float Kd       = 0.3;    // hoe snel reageren op wegschuivende lijn

// ---------- Pinnen ----------
const int A_IN1 = 10, A_IN2 = 9;    // motor A (links)
const int B_IN3 = 6,  B_IN4 = 5;    // motor B (rechts)
const int LED1 = 7, LED2 = 8;
const int IR_PIN = 4;               // LEDON - als ingang (veilig)
const int sensorPin[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

// ---------- Vaste instellingen ----------
const int RICHTING_A     = -1;
const int RICHTING_B     = -1;
const int STUUR_RICHTING = -1;
const int WIT   = 40;
const int ZWART = 650;

const unsigned long REGEL_TIJD      = 5;    // ms tussen twee regelstappen
const unsigned long MAX_KWIJT       = 800;  // ms zonder lijn -> stop
const unsigned long MAX_ALLES_ZWART = 300;  // ms alles zwart -> stop

// ---------- Variabelen ----------
int laatstePositie = 3500;
int vorigeFout = 0;
bool lijnGezien = false;
bool allesZwart = false;
bool gestopt = false;
unsigned long laatstLijnGezien = 0;
unsigned long beginAllesZwart = 0;
unsigned long laatsteRegel = 0;

void zetMotor(int pinX, int pinY, int s) {
  s = constrain(s, -255, 255);
  if (s > 0)      { analogWrite(pinX, s);  digitalWrite(pinY, LOW); }
  else if (s < 0) { digitalWrite(pinX, LOW); analogWrite(pinY, -s); }
  else            { digitalWrite(pinX, LOW); digitalWrite(pinY, LOW); }
}
void links(int s)  { zetMotor(A_IN1, A_IN2, s * RICHTING_A); }
void rechts(int s) { zetMotor(B_IN3, B_IN4, s * RICHTING_B); }
void stopAlles()   { links(0); rechts(0); }

// 0 = lijn onder S1, 3500 = midden, 7000 = lijn onder S8
int leesPositie() {
  long som = 0, gewogen = 0;
  int aantalZwart = 0;
  lijnGezien = false;
  for (int i = 0; i < 8; i++) {
    int v = analogRead(sensorPin[i]);
    long n = constrain((long)(v - WIT) * 1000 / (ZWART - WIT), 0, 1000);
    if (n > 300) { lijnGezien = true; aantalZwart++; }
    if (n > 100) { gewogen += n * (long)i * 1000; som += n; }
  }
  allesZwart = (aantalZwart >= 7);
  if (!lijnGezien) return (laatstePositie < 3500) ? 0 : 7000;   // zoeken
  laatstePositie = gewogen / som;
  return laatstePositie;
}

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(A_IN1, OUTPUT); pinMode(A_IN2, OUTPUT);
  pinMode(B_IN3, OUTPUT); pinMode(B_IN4, OUTPUT);
  pinMode(LED1, OUTPUT);  pinMode(LED2, OUTPUT);
  stopAlles();

  for (int i = 0; i < 6; i++) {     // 3 s wachten
    digitalWrite(LED1, HIGH); delay(250);
    digitalWrite(LED1, LOW);  delay(250);
  }
  laatstLijnGezien = millis();
}

void loop() {
  // ---- Gestopt: alleen knipperen ----
  if (gestopt) {
    stopAlles();
    bool aan = (millis() / 250) % 2;
    digitalWrite(LED1, aan);
    digitalWrite(LED2, aan);
    return;
  }

  // ---- Vaste regeltijd, zodat de D-term betrouwbaar werkt ----
  unsigned long nu = millis();
  if (nu - laatsteRegel < REGEL_TIJD) return;
  laatsteRegel = nu;

  int positie = leesPositie();

  // ---- Veiligheid ----
  if (lijnGezien) laatstLijnGezien = nu;
  if (nu - laatstLijnGezien > MAX_KWIJT) { gestopt = true; return; }

  if (allesZwart) {
    if (beginAllesZwart == 0) beginAllesZwart = nu;
    if (nu - beginAllesZwart > MAX_ALLES_ZWART) { gestopt = true; return; }
  } else {
    beginAllesZwart = 0;
  }

  // ---- PD-regeling ----
  int fout = (positie - 3500) * STUUR_RICHTING;
  int correctie = Kp * fout + Kd * (fout - vorigeFout);
  vorigeFout = fout;

  links(SNELHEID + correctie);
  rechts(SNELHEID - correctie);

  digitalWrite(LED1, positie < 3000);
  digitalWrite(LED2, positie > 4000);
}
