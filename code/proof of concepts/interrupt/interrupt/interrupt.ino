// ============================================================
//  PROOF OF CONCEPT - Start/stop met hardware-interrupt
//  Drukknop op D2 (INT0)
// ============================================================

const int KNOP_START = 2;           // drukknop naar GND, interne pull-up
const int LED1 = 7, LED2 = 8;

volatile bool aan = false;          // start/stop-toestand
volatile unsigned long laatsteDruk = 0;

// wordt automatisch uitgevoerd bij elke dalende flank op D2
void knopISR() {
  unsigned long nu = millis();
  if (nu - laatsteDruk > 250) {     // ontdenderen
    aan = !aan;
    laatsteDruk = nu;
  }
}

void setup() {
  pinMode(KNOP_START, INPUT_PULLUP);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(KNOP_START), knopISR, FALLING);
  Serial.begin(9600);
  Serial.println(F("Druk op de startknop (D2)"));
}

void loop() {
  static bool vorige = false;

  // LED2 toont de toestand: aan = gestart, uit = gestopt
  digitalWrite(LED2, aan);
  if (aan != vorige) {
    Serial.println(aan ? F("START") : F("STOP"));
    vorige = aan;
  }

  // LED1 knippert traag met een lange delay: de knop werkt toch meteen,
  // omdat de interrupt de lus onderbreekt
  digitalWrite(LED1, HIGH); delay(1000);
  digitalWrite(LED1, LOW);  delay(1000);
}
