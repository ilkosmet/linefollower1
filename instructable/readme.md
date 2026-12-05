# Instructable

Een instructable is een stappenplan - zonder verdere uitleg - hoe je vertrekkend van de bill of materials en gebruik makend van de technische tekeningen de robot kan nabouwen. Ook de nodige stappen om de microcontroller te compileren en te uploaden staan beschreven.  

### stap 1
bestel alle componenten uit de [bill of materials](../bill%20of%20materials)  

### stap 2
test elk onderdeel apart met de [proof of concepts](../code/proof%20of%20concepts):
* H-brug met de motoren
* sensoren
* start/stop-knop met interrupt
* draadloze communicatie met de HM-10  

### stap 3
leg alle onderdelen op de experimenteerprint (7×9 cm) en bepaal waar alles moet komen  

### stap 4
bevestig de hoofdcomponenten op hun plaats:
* Arduino Nano in het midden
* DRV8833 achteraan bij de motoren
* HM-10
* QTR-8A onderaan de voorkant, sensoren naar beneden, op ca. 3 mm van de grond
* batterijhouder (met ingebouwde aan/uit-schakelaar) bovenaan achteraan  

### stap 5
lijm de twee N20-motoren onderaan achteraan de print vast

### stap 6
leg de bedrading tussen de hoofdcomponenten volgens het [elektronisch schema](../technische%20tekeningen/elektronisch):
* DRV8833: IN1 = D9, IN2 = D10, IN3 = D6, IN4 = D5, VCC = Vbat, EEP = 5V, GND
* motoren: OUT1/OUT2 en OUT3/OUT4
* QTR-8A: 1..8 = A0..A7, IR = D4, VCC = 5V, GND
* HM-10: TXD = D11, VCC = 5V, GND
* batterij + naar Vbat (VIN van de Nano en VCC van de DRV8833), batterij - naar GND  

### stap 7
soldeer de overige onderdelen:
* condensator van 100 nF over elke motor
* elco 220 µF tussen Vbat en GND
* spanningsdeler voor de HM-10: D12 → 1 kΩ → RXD, RXD → 2 kΩ → GND
* startknop tussen D2 en GND, kalibreerknop tussen D3 en GND
* LED1 op D7 en LED2 op D8, elk via 220 Ω naar GND

### stap 8
druk de wielen op de motorassen en draai een schroef met ronde kop onderaan vooraan in de print als glijpunt  

### stap 9
controleer met een multimeter op kortsluiting tussen Vbat, 5V en GND, en plaats daarna 2 opgeladen 18650-batterijen  

### stap 10
installeer de [Arduino IDE](https://www.arduino.cc/en/software) en verbind de Nano met een USB-kabel  

### stap 11
kies in de Arduino IDE: **Tools → Board → Arduino Nano**, **Processor → ATmega328P** (bij een kloon: ATmega328P (Old Bootloader)) en de juiste **Port**  

### stap 12
upload het [testprogramma](../code/basis/testprogramma/testprogramma.ino) en test alle onderdelen op de robot via de Serial Monitor (9600 baud):
* test 1: LED's
* test 2: knoppen
* test 3: sensoren (laag op wit, hoog op zwart)
* test 4: motoren (wielen van de grond)
* test 5: Bluetooth  

### stap 13
draaien de motoren in de verkeerde richting, pas dan `RICHTING_A` / `RICHTING_B` aan in de code (1 of -1)  

### stap 14
open de [finale code](../code/finaal) (`lijnvolger_pd` of `lijnvolger_bluetooth`), klik op **Verify** (compileren) en daarna op **Upload**  

### stap 15
zet de robot op de lijn en start hem volgens de [gebruiksaanwijzing](../gebruiksaanwijzing)  

### stap 16
stuurt de robot weg van de lijn in plaats van ernaartoe, zet dan `STUUR_RICHTING` op de andere waarde (1 of -1)  

### stap 17
tune de regeling:
* begin met een lage snelheid en verhoog Kp tot de robot de lijn volgt
* verhoog Kd tot het slingeren verdwijnt
* verhoog de snelheid telkens met 10 tot de robot in de bochten bijna de lijn verliest
