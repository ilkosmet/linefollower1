# basis programma

volgende zaken werken samen in dit template project  

* instelbare parameters mbv. SerialCommands 
  * cyclus tijd
  * debug on/off
  * start/stop
* parameters worden opgeslagen in eeprom geheugen
* start/stop kan ook geactiveerd worden mbv. een externe interrupt
* draadloze communicatie

Met behulp van de cyclus kan je bvb. een knipperende led programmeren.

<br />

In deze map staan twee programma's:

| programma | doel |
|-----------|------|
| [basisprogramma](basisprogramma/basisprogramma.ino) | het skelet van de lijnvolger: alles hierboven, zonder het lijnvolgen zelf |
| [testprogramma](testprogramma/testprogramma.ino) | elk onderdeel van de robot apart testen via een menu |

## basisprogramma

### werking

* **Commando's** komen binnen via Bluetooth (HM-10, LightBlue) of via USB (Serial Monitor, 9600 baud). Een commando eindigt met Enter, of na 100 ms stilte, omdat LightBlue geen Enter meestuurt.
* **EEPROM:** de parameters zitten in één `struct` die met `EEPROM.put()` bewaard en met `EEPROM.get()` geladen wordt. Een "magic number" controleert of het EEPROM geldige data bevat. Zo niet (eerste keer), dan worden de standaardwaarden geladen.
* **Interrupt:** de startknop op D2 (INT0) wisselt tussen start en stop, met 250 ms ontdendering.
* **Cyclus:** de lus voert de regelstap uit op een vaste cyclustijd (`micros()`). Hier laat LED1 knipperen op die cyclustijd. In de [finale code](../finaal) staat op die plek de regeling: sensoren uitlezen → PID → motoren.

### commando's

| commando | functie |
|----------|---------|
| `start` / `stop` | starten / stoppen (ook met de startknop) |
| `debug on` / `debug off` | toont elke seconde het aantal uitgevoerde cycli |
| `set cycle 500000` | cyclustijd in µs (minimum 1000) |
| `params` | toont de huidige parameters |
| `reset` | terug naar de standaardwaarden |

### test

1. Upload het basisprogramma en verbind met LightBlue (of open de Serial Monitor).
2. Stuur `start` of druk op de startknop: LED2 brandt en LED1 knippert (standaard 0,5 s aan, 0,5 s uit).
3. Stuur `set cycle 100000`: LED1 knippert 5× sneller.
4. Zet de robot uit en terug aan, en stuur `params`: de cyclustijd is bewaard gebleven.
5. Stuur `debug on`: elke seconde verschijnt het aantal cycli (bij 100000 µs = 10 cycli/s).

## testprogramma

Hiermee wordt elk onderdeel apart getest. Handig bij het opbouwen van de robot en bij het zoeken naar hardwareproblemen.

Open de Serial Monitor (9600 baud) en typ een cijfer:

| cijfer | test |
|--------|------|
| 1 | LED's knipperen om beurt |
| 2 | knoppen: toont welke knop ingedrukt wordt (D2 = start, D3 = kalibreren) |
| 3 | sensoren: ruwe waarden S1 .. S8 (laag = wit, hoog = zwart) |
| 4 | motoren: links en rechts apart, daarna samen, vooruit en achteruit |
| 5 | Bluetooth: berichten van en naar de smartphone, `q` om te stoppen |

Test 2 en 3 stoppen door iets te typen en op Enter te drukken.
