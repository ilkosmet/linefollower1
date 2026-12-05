# Gebruiksaanwijzing

De robot heeft twee programma's (zie [code/finaal](../code/finaal)):
* **lijnvolger_pd**: geteste rijversie, vaste parameters, vertrekt vanzelf
* **lijnvolger_bluetooth**: zelfde rijgedrag, maar instelbaar via Bluetooth en met start- en kalibreerknop

### opladen / vervangen batterijen
De robot werkt op **2× 18650 Li-ion-batterijen** (3,7 V per cel, samen ± 7,4 V) in een batterijhouder.

1. Zet de robot **uit** met de aan/uit-schakelaar op de batterijhouder.
2. Haal de batterijen uit de houder.
3. Laad ze op in een lader voor Li-ion 18650-cellen (laadspanning 4,2 V per cel). Laad nooit in een lader voor AA/AAA-batterijen.
4. Plaats ze terug en let op de **polariteit**: de + van de batterij aan de + van de houder. Verkeerd om plaatsen kan de elektronica beschadigen.

Opmerkingen:
* Volle batterijen geven de beste resultaten. Met bijna lege batterijen draaien de motoren trager en rijdt de robot anders dan bij het afstellen.
* Vervang beschadigde of opgezwollen cellen altijd, en gebruik altijd twee gelijke batterijen.

### draadloze communicatie
(enkel bij **lijnvolger_bluetooth**)

#### verbinding maken
> **Belangrijk:** er werd bewust gekozen voor de HM-10 omdat deze module met een **iPhone** gekoppeld kan worden. De HM-10 werkt met Bluetooth Low Energy (BLE), en dat wordt door iPhones ondersteund. Klassieke Bluetooth-modules zoals de HC-05 of HC-06 werken **niet** met een iPhone, enkel met Android of een laptop.

De robot gebruikt een **HM-10**: dat is Bluetooth Low Energy (BLE). Hij verschijnt **niet** in de gewone Bluetooth-instellingen van de gsm. Gebruik de app **LightBlue** (iOS en Android).

1. Zet de robot aan.
2. Open LightBlue en zoek het toestel **HMSoft** (of BT05). Tik op **Connect**.
3. Open de service **FFE0** en daarin de characteristic **FFE1**.
4. Zet rechtsboven het formaat op **UTF-8 String**.
5. Tik op **Listen for notifications** om antwoorden van de robot te zien.
6. Bij **Write new value** typ je een commando en verstuur je het.

Via de laptop kan het ook: verbind met de USB-kabel en open de Serial Monitor van de Arduino IDE (9600 baud, "Newline").

#### commando's
debug [on/off]  
start  
stop  
set cycle [µs]  
set power [0..255]  
set diff [0..1]  
set kp [0..]  
set ki [0..]  
set kd [0..]  
calibrate black  
calibrate white  

Extra:  
params → toont alle huidige parameters  
reset → zet alle parameters terug op de standaardwaarden  

| commando | uitleg |
|----------|--------|
| `debug on` / `debug off` | stuurt elke 200 ms positie, fout, correctie en motorwaarden door (enkel tijdens afstellen) |
| `start` / `stop` | rijden / stoppen |
| `set cycle 5000` | tijd tussen twee regelstappen in µs |
| `set power 90` | basissnelheid (PWM 0..255) |
| `set diff 0.3` | hoeveel trager in scherpe bochten (0 = altijd volle snelheid, 1 = maximaal vertragen) |
| `set kp 0.035` | hoe hard er bijgestuurd wordt als de lijn uit het midden ligt |
| `set ki 0` | wegwerken van een blijvende afwijking (niet nodig, staat op 0) |
| `set kd 0.3` | dempt het slingeren |
| `calibrate white` / `calibrate black` | sensoren kalibreren (zie hieronder) |

Alle instellingen worden bewaard in het EEPROM en blijven behouden als de robot uitgezet wordt.

### kalibratie
Bij kalibreren meet de robot per sensor de waarde op wit en op zwart. Daarmee worden de metingen omgezet naar 0 (wit) .. 1000 (zwart).

**lijnvolger_bluetooth** (met de kalibreerknop, de knop **dichtst bij de Nano**):
1. Zet de robot stil met **alle sensoren op wit**. Druk op de kalibreerknop: LED1 licht kort op.
2. Zet de robot met **alle sensoren op zwart** (bv. op een zwart vlak of een stuk zwarte tape). Druk nog eens: LED2 licht kort op.
3. Klaar. De waarden zijn bewaard. Kalibreren kan ook met de commando's `calibrate white` en `calibrate black`.

Kalibreren kan enkel als de robot stilstaat.

**lijnvolger_pd**: gebruikt vaste waarden (wit = 40, zwart = 650), gemeten op het parcours. Bij een heel andere ondergrond of belichting: meet de waarden met het [testprogramma](../code/basis) (test 3) en pas `WIT` en `ZWART` aan in de code.

### settings
De robot rijdt stabiel met volgende parameters:  

| parameter | waarde |
|-----------|--------|
| power (snelheid) | 90 |
| kp | 0,035 |
| ki | 0 |
| kd | 0,3 |
| cycle | 5000 µs (5 ms) |
| diff | 0 |
| wit / zwart | 40 / 650 |

Hiermee reed de robot 3 rondes op het parcours van 4018 mm, gemiddeld ca. 0,66 m/s.

### start/stop button
**Locatie:** er zitten twee drukknoppen op de print. De **startknop** is de knop die het **verst van de Arduino Nano** staat (D2). De knop dichtst bij de Nano is de kalibreerknop (D3).

**lijnvolger_bluetooth:**
* Zet de robot op de lijn, met de lijn onder het midden van de sensor.
* Druk op de startknop (of stuur `start`): de robot vertrekt meteen en LED2 brandt.
* Nog eens drukken (of `stop`) stopt de robot.
* De knop werkt via een hardware-interrupt, dus hij reageert altijd meteen, ook tijdens het rijden.

**lijnvolger_pd:**
* Zet de robot op de lijn en zet hem **aan** met de aan/uit-schakelaar op de batterijhouder.
* LED1 knippert 3 s. Daarna vertrekt de robot.
* Stoppen: zet de robot uit met de aan/uit-schakelaar op de batterijhouder.

**Veiligheidsstop (beide versies):** de robot stopt vanzelf als hij de lijn langer dan 0,8 s kwijt is, of als hij opgetild wordt (bijna alle sensoren zwart). Beide LED's knipperen dan. Bij lijnvolger_bluetooth start je opnieuw met de startknop. Bij lijnvolger_pd zet je de robot uit en terug aan.
