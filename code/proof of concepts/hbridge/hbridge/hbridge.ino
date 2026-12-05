// ============================================================
//  PROOF OF CONCEPT - H-brug (DRV8833)
//  2 motoren onafhankelijk, traploos regelbaar in snelheid en richting
// ============================================================

const int A_IN1 = 10, A_IN2 = 9;    // motor A (links)
const int B_IN3 = 6,  B_IN4 = 5;    // motor B (rechts)

// snelheid s: -255 (volle kracht achteruit) .. 0 (stil) .. 255 (volle kracht vooruit)
void zetMotor(int pinX, int pinY, int s) {
  s = constrain(s, -255, 255);
  if (s > 0)      { analogWrite(pinX, s);  digitalWrite(pinY, LOW); }
  else if (s < 0) { digitalWrite(pinX, LOW); analogWrite(pinY, -s); }
  else            { digitalWrite(pinX, LOW); digitalWrite(pinY, LOW); }
}

// laat één motor traploos optrekken en afremmen, eerst vooruit en dan achteruit
void helling(int pinX, int pinY, const char *naam) {
  Serial.print(naam); Serial.println(F(": vooruit, traag -> snel -> traag"));
  for (int s = 0; s <= 255; s += 5)  { zetMotor(pinX, pinY, s); delay(30); }
  for (int s = 255; s >= 0; s -= 5)  { zetMotor(pinX, pinY, s); delay(30); }

  Serial.print(naam); Serial.println(F(": achteruit, traag -> snel -> traag"));
  for (int s = 0; s >= -255; s -= 5) { zetMotor(pinX, pinY, s); delay(30); }
  for (int s = -255; s <= 0; s += 5) { zetMotor(pinX, pinY, s); delay(30); }
  delay(500);
}

void setup() {
  pinMode(A_IN1, OUTPUT); pinMode(A_IN2, OUTPUT);
  pinMode(B_IN3, OUTPUT); pinMode(B_IN4, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("H-brug test - zet de robot met de wielen van de tafel"));
  delay(2000);
}

void loop() {
  // 1) elke motor apart: de andere staat stil
  helling(A_IN1, A_IN2, "Motor A (links)");
  helling(B_IN3, B_IN4, "Motor B (rechts)");

  // 2) beide tegelijk, in tegengestelde richting en met verschillende snelheid
  Serial.println(F("A vooruit snel, B achteruit traag"));
  zetMotor(A_IN1, A_IN2, 200);
  zetMotor(B_IN3, B_IN4, -100);
  delay(1500);

  Serial.println(F("A achteruit traag, B vooruit snel"));
  zetMotor(A_IN1, A_IN2, -100);
  zetMotor(B_IN3, B_IN4, 200);
  delay(1500);

  zetMotor(A_IN1, A_IN2, 0);
  zetMotor(B_IN3, B_IN4, 0);
  Serial.println(F("Stop - herhaalt na 2 s"));
  delay(2000);
}
