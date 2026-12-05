# LineFollower

Autonome lijnvolger, gebouwd als syntheseproject (HOGENT). De robot volgt een zwarte lijn op een witte ondergrond met een PD-regeling, en is gebouwd op een experimenteerprint met een Arduino Nano.

![lijnvolger](images/zijaanzicht.jpg)

🎥 [Video: de lijnvolger rijdt op het parcours](images/lijnvolger_rijdt.mp4)

  
## specifications

microcontroller: Arduino Nano

motors: N20 6V 1500 RPM

h-bridge: DRV8833

sensors: QTR-8A

batteries: 2× 18650 Li-ion

wireless communication: HM-10 (BLE)

distance sensor - motors: … mm

weight: … g

speed: 0,66 m/s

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
