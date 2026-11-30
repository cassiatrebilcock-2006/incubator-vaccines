#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// -------------------------
// PINES
// -------------------------

#define DHTPIN 4
#define DHTTYPE DHT22

#define BOTON 26
#define MOSFET 27
#define LED 25

#define SDA_OLED 21
#define SCL_OLED 22

// -------------------------
// SENSOR Y OLED
// -------------------------

DHT dht(DHTPIN, DHTTYPE);

Adafruit_SH1106G display(
  128,
  64,
  &Wire,
  -1
);

// -------------------------
// VARIABLES
// -------------------------

bool sistema = false;
bool enfriando = false;

bool botonAnterior = HIGH;

// -------------------------
// SETUP
// -------------------------

void setup() {

  Serial.begin(115200);

  pinMode(BOTON, INPUT_PULLUP);
  pinMode(MOSFET, OUTPUT);
  pinMode(LED, OUTPUT);

  digitalWrite(MOSFET, LOW);
  digitalWrite(LED, LOW);

  dht.begin();

  Wire.begin(SDA_OLED, SCL_OLED);

  display.begin(0x3C, true);

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
}

// -------------------------
// LOOP
// -------------------------

void loop() {

  // 1. LEER BOTON
  bool botonActual = digitalRead(BOTON);

  if (botonActual == LOW &&
      botonAnterior == HIGH) {

    sistema = !sistema;

    delay(250);
  }

  botonAnterior = botonActual;

  // 2. LEER TEMPERATURA
  float temperatura = dht.readTemperature();

  // 3. CONTROL DE ENFRIAMIENTO
  if (sistema == true) {

    if (temperatura > 8) {

      digitalWrite(MOSFET, HIGH);
      digitalWrite(LED, HIGH);

      enfriando = true;
    }

    if (temperatura < 8) {

      digitalWrite(MOSFET, LOW);
      digitalWrite(LED, LOW);

      enfriando = false;
    }

  } else {

    digitalWrite(MOSFET, LOW);
    digitalWrite(LED, LOW);

    enfriando = false;
  }

  // 4. SEGURIDAD
  if (isnan(temperatura)) {

    digitalWrite(MOSFET, LOW);
    digitalWrite(LED, LOW);

    enfriando = false;
  }

  // 5. PANTALLA OLED
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(5, 5);
  display.println("TEMP INTERIOR");

  if (isnan(temperatura)) {

    display.setCursor(10, 22);
    display.println("ERROR SENSOR");

  } else {

    display.setTextSize(2);
    display.setCursor(10, 20);

    display.print(temperatura, 1);
    display.println(" C");
  }

  display.setTextSize(1);
  display.setCursor(5, 50);

  display.print("Enfriamiento: ");

  if (enfriando == true) {
    display.println("ON");
  } else {
    display.println("OFF");
  }

  display.display();

  // 6. MONITOR SERIAL
  Serial.print("Sistema: ");

  if (sistema == true) {
    Serial.print("ON");
  } else {
    Serial.print("OFF");
  }

  Serial.print(" | Enfriamiento: ");

  if (enfriando == true) {
    Serial.print("ON");
  } else {
    Serial.print("OFF");
  }

  Serial.print(" | Temperatura: ");

  if (isnan(temperatura)) {

    Serial.println("ERROR");

  } else {

    Serial.print(temperatura, 1);
    Serial.println(" C");
  }

  delay(2000);
}
