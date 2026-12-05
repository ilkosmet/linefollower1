# Sensoren proof of concept

minimale hard- en software die aantoont dat minimaal 6 sensoren onafhankelijk van elkaar kunnen uitgelezen worden (geen calibratie, normalisatie of interpolatie). Hierbij moet een zo groot mogelijk bereik van de AD converter benut worden (indien van toepassing)

<br />

### hardware

![aansluitschema](aansluitschema.svg)

| onderdeel | aansluiting |
|-----------|-------------|
| Arduino Nano | voeding via USB |
| QTR-8A | VCC = 5 V, GND = GND |
| | uitgangen 1..8 = A0..A7 |
| | LEDON = D4 (als ingang, zodat de IR-leds altijd aan staan) |

De QTR-8A heeft 8 analoge uitgangen. De Nano heeft precies 8 analoge ingangen (A0..A7), dus alle 8 sensoren worden gebruikt.

### werking

Elke sensor (QRE1113) bestaat uit een IR-led en een fototransistor. Wit papier weerkaatst veel IR-licht: de spanning op de uitgang is laag. Een zwarte lijn weerkaatst weinig: de spanning is hoog.

De Nano leest elke ingang apart met `analogRead()` (10 bit, 0..1023). De code toont de **ruwe** waarden, zonder kalibratie, normalisatie of interpolatie.

### bereik van de AD-converter

De QTR-8A werkt op 5 V en de referentiespanning van de ADC is ook 5 V (standaard). Het volledige bereik 0..1023 kan dus gebruikt worden.

Gemeten op het parcours:

| ondergrond | waarde |
|------------|--------|
| wit | ca. 40 |
| zwart | ca. 600 - 700 |

Dat is een verschil van meer dan 550 stappen: ruim genoeg om de lijn betrouwbaar te herkennen.

### stappenplan

1. Sluit de QTR-8A aan zoals in de tabel hierboven.
2. Upload [sensor.ino](sensor/sensor.ino) en open de Serial Monitor (9600 baud).
3. Leg de robot op wit: alle 8 waarden zijn laag.
4. Schuif de zwarte lijn langzaam van S1 naar S8: telkens wordt enkel de waarde van de sensor(en) boven de lijn hoog.

### opmerkingen

* Staan **alle** sensoren op 1023, dan branden de IR-leds niet. Bij ons was dat een slecht contact aan de transistor op de QTR die de IR-leds schakelt. Na hersolderen werkte alles weer.
* LEDON wordt als **ingang** gezet: de QTR heeft zelf een pull-up op die lijn, dus de IR-leds staan dan altijd aan. LEDON nooit LOW sturen als die lijn ook met 5 V verbonden is.
