// ============================================================
//  PROOF OF CONCEPT - Sensoren (QTR-8A)
//  8 sensoren onafhankelijk uitlezen, ruwe waarden (0..1023)
// ============================================================

const int IR_PIN = 4;               // LEDON van de QTR - als ingang (IR-leds blijven aan)
const int sensorPin[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
const int TRAAGHEID = 300;          // ms tussen twee regels

void setup() {
  pinMode(IR_PIN, INPUT);
  Serial.begin(9600);
  Serial.println(F("S1\tS2\tS3\tS4\tS5\tS6\tS7\tS8"));
}

void loop() {
  for (int i = 0; i < 8; i++) {
    Serial.print(analogRead(sensorPin[i]));   // ruwe waarde, geen kalibratie
    Serial.print('\t');
  }
  Serial.println();
  delay(TRAAGHEID);
}
