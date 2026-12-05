# start/stop interrupt proof of concept
minimale hard- en software die de correcte werking van een start/stop drukknop aantoont, gebruik makend van een hardware interrupt

<br />

### hardware

![aansluitschema](aansluitschema.svg)

| onderdeel | aansluiting |
|-----------|-------------|
| Arduino Nano | voeding via USB |
| drukknop (start) | tussen D2 en GND (interne pull-up van de Nano) |
| LED1 | D7 met 220 Ω naar GND |
| LED2 | D8 met 220 Ω naar GND |

D2 is gekozen omdat dit op de Nano een **hardware-interrupt-pin** is (INT0). Ook D3 (INT1) kan, daar zit op onze robot de kalibreerknop.

### werking

* `attachInterrupt(digitalPinToInterrupt(2), knopISR, FALLING)` koppelt de functie `knopISR` aan de knop. Bij het indrukken gaat D2 van HIGH naar LOW (dalende flank) en wordt de functie meteen uitgevoerd, wat het hoofdprogramma ook aan het doen is.
* `knopISR` wisselt de toestand tussen start en stop.
* **Ontdenderen:** een drukknop "dendert" (geeft bij één druk meerdere flanken). Een nieuwe druk telt pas als de vorige meer dan 250 ms geleden is.
* De variabelen die in de interrupt veranderen zijn `volatile`, zodat het hoofdprogramma altijd de actuele waarde leest.

### stappenplan

1. Sluit de knop en de LED's aan zoals hierboven.
2. Upload [interrupt.ino](interrupt/interrupt.ino) en open de Serial Monitor (9600 baud).
3. LED1 knippert traag (1 s aan, 1 s uit). Het hoofdprogramma zit dus het grootste deel van de tijd in een `delay()`.
4. Druk op de knop: LED2 gaat **meteen** aan en de monitor toont `START`, ook als LED1 net midden in zijn `delay()` zit.
5. Druk nog eens: LED2 gaat uit en de monitor toont `STOP`.

### resultaat

De knop reageert onmiddellijk, ongeacht wat het hoofdprogramma aan het doen is. Elke druk wordt precies één keer geteld. In de finale code start en stopt dezelfde knop de lijnvolger.
