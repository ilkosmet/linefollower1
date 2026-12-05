# elektronisch schema

Volledig schema van de lijnvolger, getekend in EasyEDA Pro: [schema_lijnvolger.pdf](schema_lijnvolger.pdf)

![schema lijnvolger](schema_lijnvolger.png)

### overzicht aansluitingen

| onderdeel | pin | Arduino Nano |
|-----------|-----|--------------|
| DRV8833 | IN1 / IN2 (motor A) | D9 / D10 |
| | IN3 / IN4 (motor B) | D6 / D5 |
| | VCC | Vbat (met elco 220 µF naar GND) |
| | EEP | 5V |
| QTR-8A | 1 .. 8 | A0 .. A7 |
| | IR (LEDON) | D4 |
| | VCC | 5V |
| HM-10 | TXD | D11 |
| | RXD | D12 via spanningsdeler 1 kΩ / 2 kΩ |
| | VCC | 5V |
| startknop | | D2 (naar GND) |
| kalibreerknop | | D3 (naar GND) |
| LED1 / LED2 | via 220 Ω | D7 / D8 |
| batterij 2× 18650 | via aan/uit-schakelaar in de batterijhouder | VIN (Vbat) |

Over elke motor staat een ontstoringscondensator van 100 nF.
