#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// =====================================================
// PINES
// =====================================================

#define DHT_PIN       4
#define DHT_TYPE      DHT22

#define OLED_SDA      21
#define OLED_SCL      22

#define BUTTON_PIN    26
#define MOSFET_PIN    27
#define LED_PIN       25

// =====================================================
// CONTROL DE TEMPERATURA
// =====================================================

// Si llega a 8 °C o más -> encender enfriamiento
const float TEMP_ENCENDER = 8.0;

// Si baja a 5 °C o menos -> apagar enfriamiento
const float TEMP_APAGAR = 5.0;

// =====================================================
// OLED SH1106
// =====================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SH1106G display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// =====================================================
// SENSOR DHT22
// =====================================================

DHT dht(DHT_PIN, DHT_TYPE);

// =====================================================
// VARIABLES
// =====================================================

bool sistemaEncendido = false;
bool enfriamientoActivo = false;

bool botonAnterior = HIGH;

unsigned long ultimoCambioBoton = 0;
const unsigned long DEBOUNCE = 250;

unsigned long ultimaLectura = 0;
const unsigned long INTERVALO_LECTURA = 2000;

float temperatura = NAN;

// =====================================================
// ENFRIAMIENTO
// =====================================================

void encenderEnfriamiento() {

  digitalWrite(MOSFET_PIN, HIGH);
  digitalWrite(LED_PIN, HIGH);

  enfriamientoActivo = true;

  Serial.println("Enfriamiento ENCENDIDO");
}

void apagarEnfriamiento() {

  digitalWrite(MOSFET_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  enfriamientoActivo = false;

  Serial.println("Enfriamiento APAGADO");
}

// =====================================================
// BOTÓN
// =====================================================

void revisarBoton() {

  bool estadoBoton = digitalRead(BUTTON_PIN);

  if (
    estadoBoton == LOW &&
    botonAnterior == HIGH &&
    millis() - ultimoCambioBoton > DEBOUNCE
  ) {

    ultimoCambioBoton = millis();

    sistemaEncendido = !sistemaEncendido;

    if (sistemaEncendido) {

      Serial.println("SISTEMA ENCENDIDO");

    } else {

      Serial.println("SISTEMA APAGADO");
      apagarEnfriamiento();
    }
  }

  botonAnterior = estadoBoton;
}

// =====================================================
// CONTROL AUTOMÁTICO
// =====================================================

void controlarTemperatura() {

  // Si el sistema está apagado, no puede enfriar
  if (!sistemaEncendido) {

    if (enfriamientoActivo) {
      apagarEnfriamiento();
    }

    return;
  }

  // Si falla el sensor, se apaga por seguridad
  if (isnan(temperatura)) {

    if (enfriamientoActivo) {
      apagarEnfriamiento();
    }

    Serial.println("ERROR: lectura del DHT22");

    return;
  }

  // Si alcanza o supera 8 °C, encender
  if (
    !enfriamientoActivo &&
    temperatura >= TEMP_ENCENDER
  ) {

    encenderEnfriamiento();
  }

  // Si llega a 5 °C o menos, apagar
  else if (
    enfriamientoActivo &&
    temperatura <= TEMP_APAGAR
  ) {

    apagarEnfriamiento();
  }
}

// =====================================================
// OLED
// =====================================================

void actualizarOLED() {

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  // Solo mostramos temperatura interior

  display.setTextSize(1);
  display.setCursor(22, 8);
  display.println("TEMP INTERIOR");

  if (isnan(temperatura)) {

    display.setTextSize(1);
    display.setCursor(24, 32);
    display.println("ERROR SENSOR");

  } else {

    display.setTextSize(3);
    display.setCursor(13, 28);

    display.print(temperatura, 1);
    display.print(" C");
  }

  display.display();
}

// =====================================================
// MONITOR SERIAL
// =====================================================

void mostrarSerial() {

  Serial.println("----------------------------");

  Serial.print("Sistema: ");
  Serial.println(
    sistemaEncendido ? "ON" : "OFF"
  );

  Serial.print("Temperatura: ");

  if (isnan(temperatura)) {

    Serial.println("ERROR");

  } else {

    Serial.print(temperatura, 1);
    Serial.println(" C");
  }

  Serial.print("Enfriamiento: ");
  Serial.println(
    enfriamientoActivo ? "ON" : "OFF"
  );

  Serial.println("----------------------------");
}

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  delay(1000);

  // Salidas
  pinMode(MOSFET_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  // Botón
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Estado inicial seguro
  digitalWrite(MOSFET_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  // Sensor
  dht.begin();

  // I2C
  Wire.begin(OLED_SDA, OLED_SCL);

  // OLED
  if (!display.begin(0x3C, true)) {

    Serial.println("ERROR: OLED NO DETECTADA");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("OLED OK");
  Serial.println("DHT22 iniciado");

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("COOLER VACUNAS");

  display.setCursor(25, 35);
  display.println("Iniciando...");

  display.display();

  delay(1500);
}

// =====================================================
// LOOP
// =====================================================

void loop() {

  // Leer botón constantemente
  revisarBoton();

  // Leer temperatura cada 2 segundos
  if (
    millis() - ultimaLectura
    >= INTERVALO_LECTURA
  ) {

    ultimaLectura = millis();

    temperatura = dht.readTemperature();

    controlarTemperatura();

    actualizarOLED();

    mostrarSerial();
  }
}
