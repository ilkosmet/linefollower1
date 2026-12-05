# LineFollower

Autonome lijnvolger, gebouwd als syntheseproject (HOGENT). De robot volgt een zwarte lijn op een witte ondergrond met een PD-regeling, en is gebouwd op een experimenteerprint met een Arduino Nano.

![lijnvolger](images/zijaanzicht.jpg)

🎥 [Video: de lijnvolger rijdt op het parcours](images/lijnvolger_rijdt.mp4)

| bovenaanzicht | onderaanzicht | achteraanzicht |
|---|---|---|
| ![bovenaanzicht](images/bovenaanzicht.jpg) | ![onderaanzicht](images/onderaanzicht.jpg) | ![achteraanzicht](images/achteraanzicht.jpg) |

  
## specifications

microcontroller: Arduino Nano (ATmega328P, 16 MHz)

motors: 2× Aslong JGA12-N20-10 DC-motor met vertraging, 6 V, 1500 RPM, met Pololu wielen 32×7 mm

h-bridge: DRV8833 (dubbele H-brug)

sensors: Pololu QTR-8A, 8 analoge reflectiesensoren (QRE1113)

batteries: 2× 18650 Li-ion (BAK N18650CL-29, 2900 mAh), in serie ± 7,4 V

wireless communication: HM-10 Bluetooth 4.0 (BLE), app LightBlue

distance sensor - motors: … mm

weight: … g

speed: gemiddeld ca. 0,66 m/s (3 rondes op het parcours van 4018 mm)

<br />

## inhoud van deze repository

| map | inhoud |
|-----|--------|
| [bill of materials](bill%20of%20materials) | onderdelenlijst met prijzen |
| [code/proof of concepts](code/proof%20of%20concepts) | H-brug, sensoren, interrupt en draadloze communicatie, elk met aansluitschema |
| [code/basis](code/basis) | basisprogramma (commando's, EEPROM, interrupt, Bluetooth) en testprogramma |
| [code/finaal](code/finaal) | finale code: geteste PD-versie en Bluetooth-versie |
| [datasheets](datasheets) | datasheets van de onderdelen |
| [gebruiksaanwijzing](gebruiksaanwijzing) | batterijen, Bluetooth, kalibratie, instellingen, startknop |
| [technische tekeningen](technische%20tekeningen) | elektronisch schema (EasyEDA) en mechanisch ontwerp |
| [instructable](instructable) | stappenplan om de lijnvolger na te bouwen |
