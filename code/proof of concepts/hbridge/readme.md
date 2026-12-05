# H-Bridge proof of concept

minimale hard- & software + stappenplan dat aantoont dat 2 motoren onafhankelijk van elkaar kunnen draaien, en (traploos) regelbaar zijn in snelheid en draairichting.

<br />

### hardware

![aansluitschema](aansluitschema.svg)

| onderdeel | aansluiting |
|-----------|-------------|
| Arduino Nano | voeding via USB of via de batterijen |
| DRV8833 | VM = batterijspanning (2× 18650), GND gemeenschappelijk met de Nano |
| | AIN1 = D10, AIN2 = D9 (motor A, links) |
| | BIN1 = D6, BIN2 = D5 (motor B, rechts) |
| | AOUT1/AOUT2 = motor A, BOUT1/BOUT2 = motor B |
| 2× N20-motor | 100 nF ontstoringscondensator over elke motor |

Alle vier de ingangen van de DRV8833 hangen aan PWM-pinnen van de Nano. Zo kan de snelheid in beide richtingen traploos geregeld worden.

### werking

Per motor wordt de ene ingang met PWM (`analogWrite`, 0..255) aangestuurd en de andere ingang LOW gezet:

| IN1 | IN2 | motor |
|-----|-----|-------|
| PWM | LOW | vooruit, snelheid = PWM |
| LOW | PWM | achteruit, snelheid = PWM |
| LOW | LOW | stil (vrijloop) |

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
