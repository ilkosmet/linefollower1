# finale code

Er zijn twee versies:

| versie | beschrijving | status |
|--------|--------------|--------|
| [lijnvolger_pd](lijnvolger_pd/lijnvolger_pd.ino) | PD-regeling met vaste parameters, vertrekt vanzelf na 3 s | **getest**: 3 rondes, gemiddeld ca. 0,66 m/s |
| [lijnvolger_bluetooth](lijnvolger_bluetooth/lijnvolger_bluetooth.ino) | dezelfde regeling + parameters instellen via Bluetooth, EEPROM, start- en kalibreerknop | niet getest op de robot |

Beide versies gebruiken dezelfde rijlogica en dezelfde parameters.

## werking

### 1. positie van de lijn bepalen

De 8 sensoren (A0..A7) geven een waarde tussen 0 en 1023. Die wordt genormaliseerd naar 0 (wit) .. 1000 (zwart) met de gemeten waarden voor wit (40) en zwart (650):

```
n = (waarde - WIT) * 1000 / (ZWART - WIT)      begrensd tussen 0 en 1000
```

Daarna wordt een **gewogen gemiddelde** berekend: sensor i krijgt gewicht i × 1000.

```
positie = Σ (n[i] × i × 1000) / Σ n[i]
```

Resultaat: **0** = lijn onder S1, **3500** = lijn in het midden, **7000** = lijn onder S8.  
Ziet geen enkele sensor de lijn, dan wordt 0 of 7000 teruggegeven, afhankelijk van waar de lijn het laatst gezien werd. Zo blijft de robot de lijn zoeken in de juiste richting.

### 2. PD-regeling

```
fout       = positie - 3500
correctie  = Kp × fout + Kd × (fout - vorigeFout)
links      = snelheid + correctie
rechts     = snelheid - correctie
```

* **Kp** stuurt bij in verhouding tot hoe ver de lijn uit het midden ligt.
* **Kd** reageert op hoe snel de lijn wegschuift en dempt het slingeren.
* De regeling loopt op een **vaste cyclustijd van 5 ms**, zodat de D-term elke keer over dezelfde tijd rekent.

### 3. veiligheidsstop

De motoren stoppen en beide LED's knipperen als:
* de lijn langer dan **800 ms** niet gezien wordt (robot van de baan)
* **7 of meer** sensoren langer dan **300 ms** zwart zien (robot opgetild of op een zwart vlak)

## parameters

| parameter | waarde | betekenis |
|-----------|--------|-----------|
| snelheid | 90 | basissnelheid (PWM 0..255) |
| Kp | 0,035 | proportionele versterking |
| Kd | 0,3 | differentiële versterking |
| cyclustijd | 5 ms | tijd tussen twee regelstappen |
| WIT / ZWART | 40 / 650 | sensorwaarden voor normalisatie |

Afstellen: eerst met lage snelheid Kp zoeken waarbij de robot de lijn volgt, daarna Kd verhogen tot het slingeren weg is, en dan telkens de snelheid +10 tot de robot in de bochten bijna de lijn verliest.

## lijnvolger_bluetooth

Extra ten opzichte van de PD-versie:

* parameters instellen via Bluetooth (HM-10, app LightBlue) of USB, en bewaren in het EEPROM
* startknop (D2) via hardware-interrupt: start / stop
* kalibreerknop (D3): 1e druk = wit kalibreren, 2e druk = zwart kalibreren (per sensor)
* `diff`: optioneel trager rijden in scherpe bochten
* vertrekt **niet** vanzelf: startknop of commando `start`

| commando | functie |
|----------|---------|
| `start` / `stop` | rijden / stoppen |
| `debug on` / `debug off` | positie, fout, correctie en motorwaarden doorsturen |
| `params` | huidige parameters tonen |
| `set power 90` | basissnelheid (0..255) |
| `set kp 0.035` / `set ki 0` / `set kd 0.3` | regelparameters |
| `set cycle 5000` | cyclustijd in µs |
| `set diff 0.3` | 0..1: hoeveel trager in bochten (0 = altijd volle snelheid) |
| `calibrate white` / `calibrate black` | sensoren kalibreren via commando |
| `reset` | standaardwaarden terugzetten |
