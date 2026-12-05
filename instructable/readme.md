# Instructable

Een instructable is een stappenplan - zonder verdere uitleg - hoe je vertrekkend van de bill of materials en gebruik makend van de technische tekeningen de robot kan nabouwen. Ook de nodige stappen om de microcontroller te compileren en te uploaden staan beschreven.  

### stap 1
bestel alle componenten uit de [bill of materials](../bill%20of%20materials)  

### stap 2
test de belangrijkste componenten afzonderlijk op een breadboard met de [proof of concepts](../code/proof%20of%20concepts): H-brug, sensoren, interrupt en draadloze communicatie  

### stap 3
leg alle componenten op de experimenteerprint (7×9 cm) en bepaal hun plaats:
* Arduino Nano in het midden
* DRV8833 en de elco van 220 µF bij de motoren (achteraan)
* QTR-8A onder de voorkant van de print
* HM-10, drukknoppen en LED's op een vrije plaats bovenaan
* batterijhouder achteraan boven de motoren  

### stap 4
soldeer de Arduino Nano, de DRV8833 en de HM-10 op de print  

### stap 5
soldeer de verbindingen volgens het [elektronisch schema](../technische%20tekeningen/elektronisch):
* DRV8833: IN1 = D9, IN2 = D10, IN3 = D6, IN4 = D5, VCC = Vbat, EEP = 5V, GND
* QTR-8A: 1..8 = A0..A7, IR = D4, VCC = 5V, GND
* HM-10: TXD = D11, RXD = D12 via spanningsdeler 1 kΩ / 2 kΩ, VCC = 5V, GND
* startknop tussen D2 en GND, kalibreerknop tussen D3 en GND
* LED1 op D7 en LED2 op D8, elk via 220 Ω naar GND
* elco 220 µF tussen Vbat en GND  

### stap 6
soldeer een condensator van 100 nF over de aansluitingen van elke motor  

### stap 7
bevestig de twee N20-motoren onderaan achteraan de print met dubbelzijdige tape en verbind ze met OUT1/OUT2 en OUT3/OUT4 van de DRV8833  

### stap 8
druk de wielen op de motorassen  

### stap 9
bevestig de QTR-8A onderaan de voorkant van de print, met de sensoren naar beneden, op ca. 3 mm van de grond  

### stap 10
draai een schroef met ronde kop onderaan vooraan in de print als glijpunt, zodat de robot horizontaal staat  

### stap 11
bevestig de batterijhouder bovenaan achteraan en verbind de + via de aan/uit-schakelaar met Vbat (VIN van de Nano en VCC van de DRV8833), de - met GND  

### stap 12
controleer met een multimeter op kortsluiting tussen Vbat, 5V en GND, en plaats daarna 2 opgeladen 18650-batterijen  

### stap 13
installeer de [Arduino IDE](https://www.arduino.cc/en/software) en verbind de Nano met een USB-kabel  

### stap 14
kies in de Arduino IDE: **Tools → Board → Arduino Nano**, **Processor → ATmega328P** (bij een kloon: ATmega328P (Old Bootloader)) en de juiste **Port**  

### stap 15
upload het [testprogramma](../code/basis/testprogramma/testprogramma.ino) en test alle onderdelen via de Serial Monitor (9600 baud):
* test 1: LED's
* test 2: knoppen
* test 3: sensoren (laag op wit, hoog op zwart)
* test 4: motoren (wielen van de grond)
* test 5: Bluetooth  

### stap 16
draaien de motoren in de verkeerde richting, pas dan `RICHTING_A` / `RICHTING_B` aan in de code (1 of -1)  

### stap 17
open de [finale code](../code/finaal) (`lijnvolger_pd` of `lijnvolger_bluetooth`), klik op **Verify** (compileren) en daarna op **Upload**  

### stap 18
zet de robot op de lijn en start hem volgens de [gebruiksaanwijzing](../gebruiksaanwijzing)  

### stap 19
stuurt de robot weg van de lijn in plaats van ernaartoe, zet dan `STUUR_RICHTING` op de andere waarde (1 of -1)  

### stap 20
tune de regeling:
* begin met een lage snelheid en verhoog Kp tot de robot de lijn volgt
* verhoog Kd tot het slingeren verdwijnt
* verhoog de snelheid telkens met 10 tot de robot in de bochten bijna de lijn verliest  

<br />

![zijaanzicht](../images/zijaanzicht.jpg)

| bovenaanzicht | onderaanzicht | achteraanzicht |
|---|---|---|
| ![bovenaanzicht](../images/bovenaanzicht.jpg) | ![onderaanzicht](../images/onderaanzicht.jpg) | ![achteraanzicht](../images/achteraanzicht.jpg) |
