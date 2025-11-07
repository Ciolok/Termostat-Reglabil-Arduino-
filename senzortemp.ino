#include <OneWire.h>
#include <DallasTemperature.h>
#define ONE_WIRE_BUS 9
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

int pluspin = 2;
int minuspin = 7;
int ledVerde = 6;
int ledRosu = 5;
int ledGalben = 3;
const int butonPin = 11;
int buzzerPin = 10;

bool sistemPornit = false;
bool sistemPornitPrev = false;
bool ultimaStareButon = LOW;
unsigned long ultimaApasare = 0;
const int debounceDelay = 50;

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

float pragtemp = 55.0;
bool buzzerPornit = false;
bool dejaAnuntat = false;
bool stabilizat = false;
int lowSlopeCount = 0;
int citiriConsecutive = 0;
float ultimatemp = 0;
unsigned long buzzerOn;

const float slopeEps = 0.05;
const float diferentamax = 0.5;
const int consecutiveLowSlope = 5;
const int pragCitiri = 30;

void resetStare(bool estePornit) {
  digitalWrite(buzzerPin, LOW);
  buzzerPornit = false;
  dejaAnuntat = false;
  buzzerOn = 0;
  stabilizat = false;
  citiriConsecutive = 0;
  lowSlopeCount = 0;
  ultimatemp = 0;

  if (estePornit) {
    digitalWrite(ledRosu, LOW);
    digitalWrite(ledGalben, HIGH);
    digitalWrite(ledVerde, LOW);
  } else {
    digitalWrite(ledRosu, HIGH);
    digitalWrite(ledGalben, LOW);
    digitalWrite(ledVerde, LOW);
  }

  lcd.clear();
  Serial.println("-resetare stare");
}

void setup() {
  Serial.begin(9600);
  sensors.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();

  pinMode(butonPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledRosu, OUTPUT);
  pinMode(ledGalben, OUTPUT);
  pinMode(pluspin, INPUT_PULLUP);
  pinMode(minuspin, INPUT_PULLUP);
}

void loop() {
  // ===== buton cu debounce =====
  bool citireCurenta = digitalRead(butonPin);
  if (citireCurenta == HIGH && ultimaStareButon == LOW && (millis() - ultimaApasare > debounceDelay)) {
    sistemPornit = !sistemPornit;
    ultimaApasare = millis();
    Serial.print("Sistemul este acum: ");
    Serial.println(sistemPornit ? "PORNIT" : "OPRIT");
  }
  ultimaStareButon = citireCurenta;

  // ===== plus / minus prag =====
  if (digitalRead(pluspin) == HIGH) { pragtemp += 0.5; delay(150); }
  if (digitalRead(minuspin) == HIGH) { pragtemp -= 0.5; delay(150); }

  // ===== detectie tranzitie ON/OFF =====
  if (sistemPornit != sistemPornitPrev) {
    resetStare(sistemPornit);
    sistemPornitPrev = sistemPornit;
  }

  // ===== daca e oprit =====
  if (!sistemPornit) {
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledRosu, HIGH);
    digitalWrite(ledGalben, LOW);
    digitalWrite(ledVerde, LOW);
    lcd.setCursor(0, 0);
    lcd.print("Sistem Oprit    ");
    lcd.setCursor(0, 1);
    lcd.print("Temp set: ");
    lcd.print(pragtemp, 1);
    lcd.print(" C  ");
    delay(500);
    return;
  }

  // ===== sistem PORNIT =====
  sensors.requestTemperatures();
  float temperatura = sensors.getTempCByIndex(0);

  // ===== stabilizare =====
  if (!stabilizat) {
    if (abs(temperatura - ultimatemp) < diferentamax) {
      citiriConsecutive++;
    } else {
      citiriConsecutive = 0;
    }

    float dt = 0.5f;
    float slope = abs(temperatura - ultimatemp) / dt;
    if (slope < slopeEps) lowSlopeCount++;
    else lowSlopeCount = 0;

    ultimatemp = temperatura;

    if (citiriConsecutive >= pragCitiri && lowSlopeCount >= consecutiveLowSlope) {
      stabilizat = true;
      Serial.println(">>> Temperatura s-a stabilizat");
      lcd.clear();
    }

    // afis stabilizare
    digitalWrite(ledRosu, LOW);
    digitalWrite(ledGalben, HIGH);
    digitalWrite(ledVerde, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Stab. temp....  ");
    lcd.setCursor(0, 1);
    lcd.print("Temp: ");
    lcd.print(temperatura, 1);
    lcd.print(" C   ");

    delay(800);
    return;
  }

  // ===== stabilizat =====
  digitalWrite(ledVerde, HIGH);
  digitalWrite(ledGalben, LOW);
  digitalWrite(ledRosu, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperatura, 1);
  lcd.print(" C   ");

  lcd.setCursor(0, 1);
  lcd.print("Set: ");
  lcd.print(pragtemp, 1);
  lcd.print(" C     ");

  // ===== buzzer logic =====
  if (temperatura <= pragtemp && !buzzerPornit && !dejaAnuntat) {
    digitalWrite(buzzerPin, HIGH);
    buzzerOn = millis();
    buzzerPornit = true;
    dejaAnuntat = true;
  }

  if (buzzerPornit && (millis() - buzzerOn >= 60000)) {
    digitalWrite(buzzerPin, LOW);
    buzzerPornit = false;
  }

  if (temperatura > pragtemp) {
    dejaAnuntat = false;
  }

  delay(500);
}
