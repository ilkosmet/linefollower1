# draadloze communicatie proof of concept
minimale hard- en software waarmee aangetoond wordt dat duplex kan gecommuniceerd worden tussen de microcontroller en een smartphone, gebruik makend van LightBlue (iOS/Android)
<br />

### configuratie

![aansluitschema](aansluitschema.svg)

| onderdeel | aansluiting |
|-----------|-------------|
| Arduino Nano | voeding via USB |
| HM-10 (BLE 4.0) | VCC = 5 V, GND = GND |
| | TXD → D11 (rechtstreeks) |
| | RXD ← D12 via spanningsdeler: D12 → 1 kΩ → RXD, RXD → 2 kΩ → GND |
| LED1 | D7 met 220 Ω naar GND |

* De HM-10 werkt intern op 3,3 V. De spanningsdeler zet de 5 V van D12 om naar ca. 3,3 V voor de RXD-pin.
* De communicatie loopt via `SoftwareSerial` op D11/D12, zodat de gewone seriële poort (USB) vrij blijft voor de Serial Monitor.
* Baudrate HM-10: 9600 (fabrieksinstelling).

Instellingen in LightBlue:
1. Zoek het toestel **HMSoft** (of **BT05**) en verbind.
2. Open de service **FFE0** → characteristic **FFE1**.
3. Zet het formaat (rechtsboven) op **UTF-8 String**.
4. *Write new value* = tekst naar de Arduino sturen. *Listen for notifications* = tekst van de Arduino ontvangen.

### opmerkingen

> **Belangrijk:** er werd bewust gekozen voor de HM-10 omdat deze module met een **iPhone** gekoppeld kan worden. De HM-10 werkt met Bluetooth Low Energy (BLE), en dat wordt door iPhones ondersteund. Klassieke Bluetooth-modules zoals de HC-05 of HC-06 werken **niet** met een iPhone, enkel met Android of een laptop.


* De HM-10 is **Bluetooth Low Energy**. Hij verschijnt niet in de gewone Bluetooth-instellingen van de gsm en werkt niet met klassieke Bluetooth-terminal-apps. Gebruik een BLE-app zoals LightBlue.
* LightBlue stuurt geen Enter mee. De code beschouwt een bericht als compleet na 100 ms zonder nieuwe tekens.
* TX en RX worden gekruist: TXD van de module gaat naar de RX-pin van de Arduino (D11) en omgekeerd.

### gebruiksaanwijzing

1. Upload [wireless_communication.ino](wireless_communication/wireless_communication.ino) en open de Serial Monitor (9600 baud).
2. Verbind met LightBlue zoals hierboven en zet notificaties aan.
3. **Smartphone → Arduino:** stuur `led on`. LED1 gaat aan, de Serial Monitor toont het ontvangen bericht en de gsm krijgt `LED1 aan` terug. `led off` zet de LED weer uit. Andere tekst wordt teruggestuurd als `echo: ...`.
4. **Arduino → smartphone:** typ tekst in de Serial Monitor en druk op Enter. De tekst verschijnt in LightBlue.

Zo is aangetoond dat er in **beide richtingen** gecommuniceerd kan worden. In de finale code worden zo de parameters (snelheid, Kp, Kd, ...) aangepast en start/stop gestuurd.
