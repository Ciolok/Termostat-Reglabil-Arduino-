Termostat Reglabil (Arduino UNO)

Acest proiect reprezintă un termostat reglabil pentru lichide realizat cu Arduino, care permite:
- măsurarea temperaturii în timp real
- reglarea pragurilor de temperatură prin butoane (+, -)
- afișarea valorilor pe un ecran LCD ( temperatura de prag, temperatura in timp real)

Componente folosite:
- Arduino UNO
- Senzor de temperatură DS18B20
- Ecran LCD 16x2 (I2C)
- 3 butoane tactile (ON/OFF, +, -)
- LED verde, roșu, galben
- Buzzer
- 4 Rezistențe 10kΩ si una 5,1k și fire de conexiune
- Breadboard

Funcționare
1. La pornire, prin butoanele + și - se setează temperatura de prag
2. Sistemul așteaptă stabilizarea temperaturii senzorului. (Indicata de LED-ul galben)
2. După stabilizare, LED-ul verde indică funcționarea normală.
3. Dacă temperatura depășește pragul, buzzerul se activează.

Cod
Codul complet se află în folderul `src/termostat.ino`.

Schemă electrică
Se regaseste in folderul "schematics"

Imagini reale
Imaginile si videoclipul cu functionalitatea proiectului se regasesc in folderul "photos and video"

Realizat de 
Cioloca Șerban -Student UTCN - Facultatea de Automatică și Calculatoare