# H-Bridge proof of concept

minimale hard- & software + stappenplan dat aantoont dat 2 motoren onafhankelijk van elkaar kunnen draaien, en (traploos) regelbaar zijn in snelheid en draairichting.

<br />

### hardware

![aansluitschema](aansluitschema.svg)

| onderdeel | aansluiting |
|-----------|-------------|
| 2× 18650 | via de aan/uit-schakelaar (in de batterijhouder) naar Vbat (± 7,4 V) |
| Arduino Nano | VIN = Vbat, GND gemeenschappelijk |
| DRV8833 | VCC = Vbat, met elco 220 µF naar GND (buffer motorvoeding) |
| | EEP (enable) = 5 V van de Nano: driver altijd actief |
| | IN1 = D9, IN2 = D10 → OUT1/OUT2 = motor A |
| | IN3 = D6, IN4 = D5 → OUT3/OUT4 = motor B |
| 2× N20-motor | 100 nF ontstoringscondensator over elke motor |

Alle vier de ingangen van de DRV8833 hangen aan PWM-pinnen van de Nano. Zo kan de snelheid in beide richtingen traploos geregeld worden.

### werking

Per motor wordt de ene ingang met PWM (`analogWrite`, 0..255) aangestuurd en de andere ingang LOW gezet:

| IN1 (D9) | IN2 (D10) | motor A |
|-----|-----|-------|
| PWM | LOW | draait in de ene richting, snelheid = PWM |
| LOW | PWM | draait in de andere richting, snelheid = PWM |
| LOW | LOW | stil (vrijloop) |

Voor motor B werkt dit hetzelfde met IN3 (D6) en IN4 (D5).

In de code zit dit in één functie `zetMotor(pinX, pinY, s)` met `s` van -255 (volle kracht achteruit) tot 255 (volle kracht vooruit).

### stappenplan

1. Sluit de DRV8833 en de motoren aan zoals in de tabel hierboven.
2. Zet de robot met de wielen **van de tafel**.
3. Upload [hbridge.ino](hbridge/hbridge.ino) en open de Serial Monitor (9600 baud).
4. Batterij aan.
5. Controleer:
   * motor A trekt traploos op en remt af, eerst vooruit en dan achteruit, terwijl motor B stilstaat
   * daarna hetzelfde voor motor B, terwijl motor A stilstaat
   * daarna draaien beide motoren tegelijk in tegengestelde richting en met een verschillende snelheid

### resultaat

Beide motoren draaien onafhankelijk van elkaar, in beide richtingen, met traploos regelbare snelheid. 

Opmerking: op de robot bleken beide motoren omgekeerd aangesloten. In de finale code wordt dat in software rechtgezet met `RICHTING_A = -1` en `RICHTING_B = -1`.
