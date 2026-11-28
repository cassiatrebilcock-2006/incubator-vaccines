# Incubator Vaccines

Proyecto desarrollado para el curso **Electrónica para Ingeniería Biomédica**, orientado al desarrollo de un sistema electrónico de monitoreo y control térmico para un cooler destinado al transporte y conservación de vacunas.

El sistema utiliza un **ESP32 DevKit V1** como unidad principal de control. La temperatura interior es medida mediante un sensor **DHT22** y mostrada en una pantalla **OLED SH1106**. El ESP32 controla automáticamente una celda Peltier y sus ventiladores mediante un módulo MOSFET externo.

La versión final presentada corresponde a un prototipo funcional montado en **protoboard**.

---

## Estado del proyecto

### Versión presentada

La versión utilizada para la defensa final incorpora:

- ESP32 DevKit V1.
- Sensor de temperatura DHT22.
- Pantalla OLED SH1106 de 128 × 64 píxeles.
- Botón de encendido y apagado lógico.
- LED indicador del sistema de enfriamiento.
- Módulo MOSFET externo.
- Celda Peltier de 12 V.
- Ventiladores de refrigeración.
- Montaje electrónico de control en protoboard.

### Funciones implementadas

- Medición de temperatura interior del cooler.
- Visualización de temperatura mediante OLED.
- Encendido y apagado lógico mediante botón.
- Activación automática del sistema de enfriamiento.
- Control de Peltier y ventiladores mediante MOSFET.
- Indicador LED cuando el sistema de enfriamiento está activo.
- Protección ante una lectura inválida del sensor.
- Información de diagnóstico mediante Monitor Serial.

---

## Evolución del proyecto

Inicialmente se diseñó y fabricó una PCB que integraba:

- ESP32 DevKit V1.
- Dos sensores DS18B20.
- OLED.
- LED.
- Entrada de alimentación mediante convertidor buck.
- Interfaz hacia un MOSFET externo.
- Alimentación desde una batería AGM de 12 V.

Durante las pruebas de integración se identificaron problemas relacionados con la detección estable de los sensores DS18B20 y con la complejidad de la etapa de alimentación.

Para mejorar la estabilidad del prototipo y reducir los puntos de falla se decidió realizar una simplificación de la arquitectura final.

Los DS18B20 fueron reemplazados por un **DHT22** y la electrónica de control fue montada en protoboard.

Los archivos de la PCB original se mantienen en el repositorio como evidencia del proceso de diseño, fabricación e iteración del proyecto.

La evolución técnica completa se encuentra documentada en:

`docs/bitacora.md`

---

## Arquitectura final

El flujo principal del sistema es:

```text
DHT22
  │
  ▼
ESP32
  │
  ├────────→ OLED
  │          muestra temperatura
  │
  ├────────→ LED
  │          indica enfriamiento activo
  │
  └────────→ MOSFET
              │
              ▼
       Peltier + ventiladores
```

El botón permite cambiar el estado lógico del sistema entre encendido y apagado.

La alimentación de la electrónica de control y la etapa de potencia se mantienen separadas.

```text
USB 5 V
   │
   ▼
 ESP32
   │
   ├── DHT22
   ├── OLED
   ├── botón
   ├── LED
   └── señal de control al MOSFET


Alimentación 12 V
   │
   ▼
 MOSFET
   │
   ▼
Peltier + ventiladores
```

---

## Conexiones del ESP32

| Función | Pin ESP32 |
|---|---:|
| DHT22 OUT | GPIO4 |
| OLED SDA | GPIO21 |
| OLED SCL/SCK | GPIO22 |
| LED | GPIO25 |
| Botón | GPIO26 |
| Control MOSFET | GPIO27 |

### DHT22

```text
DHT22 +   → 3V3
DHT22 -   → GND
DHT22 OUT → GPIO4
```

### OLED SH1106

```text
OLED VCC → 3V3
OLED GND → GND
OLED SDA → GPIO21
OLED SCK → GPIO22
```

### Botón

```text
Botón → GPIO26
Botón → GND
```

El firmware utiliza `INPUT_PULLUP`, por lo que no se requiere una resistencia pull-up externa.

### LED

```text
GPIO25 → resistencia de 330 Ω → LED → GND
```

El LED se enciende cuando el sistema de enfriamiento está activo.

### MOSFET

```text
GPIO27 → TRIG/PWM del MOSFET
GND ESP32 → GND de control del MOSFET
```

La corriente de la celda Peltier no circula por el ESP32.

---

## Control de temperatura

El firmware utiliza una lógica de histéresis para evitar encendidos y apagados rápidos alrededor de un único valor de temperatura.

Los umbrales definidos son:

```text
Temperatura >= 8 °C
→ Enfriamiento ENCENDIDO

Temperatura <= 5 °C
→ Enfriamiento APAGADO
```

Entre 5 °C y 8 °C el sistema mantiene el estado anterior.

Cuando el enfriamiento está activo:

- MOSFET: ON
- Peltier: ON
- Ventiladores: ON
- LED: ON

Cuando el enfriamiento está desactivado:

- MOSFET: OFF
- Peltier: OFF
- Ventiladores: OFF
- LED: OFF

Si el DHT22 entrega una lectura inválida, el firmware desactiva el enfriamiento como medida de seguridad.

---

## Pantalla OLED

La pantalla muestra únicamente la temperatura interior del cooler para simplificar la interfaz.

Ejemplo:

```text
TEMP INTERIOR

   6.4 C
```

La información adicional de diagnóstico puede observarse mediante el Monitor Serial.

---

## Firmware

El código utilizado para la versión final se encuentra en:

`firmware/cooler_vacunas_final.ino`

### Placa

ESP32 DevKit V1.

### Entorno de desarrollo

Arduino IDE.

### Bibliotecas utilizadas

Instalar mediante el Library Manager de Arduino IDE:

- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- Adafruit GFX Library
- Adafruit SH110X

También se requiere instalar el soporte:

- ESP32 by Espressif Systems

---

## Compilación y carga

1. Abrir `firmware/cooler_vacunas_final.ino` en Arduino IDE.
2. Conectar el ESP32 mediante USB.
3. Seleccionar una placa compatible, por ejemplo:

```text
ESP32 Dev Module
```

4. Seleccionar el puerto COM correspondiente.
5. Instalar las bibliotecas indicadas anteriormente.
6. Compilar el programa.
7. Cargar el firmware al ESP32.
8. Abrir el Monitor Serial a:

```text
115200 baudios
```

---

## Comprobación inicial

Después de cargar el firmware:

1. Encender el ESP32.
2. Verificar que la OLED muestre la temperatura medida por el DHT22.
3. Presionar el botón para habilitar el sistema.
4. Comprobar que el Monitor Serial indique el estado del sistema.
5. Si la temperatura es igual o superior a 8 °C, el ESP32 debe activar el MOSFET.
6. Al activarse el MOSFET deben encenderse:
   - Peltier.
   - Ventiladores.
   - LED indicador.
7. Cuando la temperatura llegue a 5 °C o menos, el sistema debe desactivar el enfriamiento.

---

## Estructura del repositorio

```text
incubator-vaccines/
│
├── README.md
│
├── LICENSE
│
├── docs/
│   ├── bitacora.md
│   ├── datasheets/
│   └── informes/
│
├── electronica/
│   ├── kicad/
│   ├── libraries/
│   └── outputs/
│
├── firmware/
│   └── cooler_vacunas_final.ino
│
└── software/
```

---

## Diseño electrónico y PCB

Durante la Parte II del proyecto se diseñó y fabricó una PCB mediante KiCad.

Los archivos originales se conservan en:

`electronica/kicad/`

Los archivos de fabricación y BOM se encuentran en:

`electronica/outputs/`

La PCB corresponde a una etapa anterior del desarrollo y **no es el montaje utilizado en la versión final presentada**.

Se conserva para documentar el proceso de diseño, fabricación, pruebas e iteración del sistema.

Cabe aclarar que es perfectamente util si en un futuro se quisiera hacer el montaje utilizando la pcb, con una ligeras modificaciones segun el objetivo que se desee dar.
---

## Software externo

La versión final no requiere una aplicación externa.

Toda la lógica de adquisición, procesamiento y control se ejecuta directamente en el ESP32.

---

## Limitaciones

El prototipo corresponde a una implementación académica y de demostración.

No corresponde a un dispositivo médico certificado ni debe utilizarse para almacenamiento clínico real de vacunas sin validaciones adicionales de seguridad, precisión, estabilidad térmica y funcionamiento.

La versión final está orientada a demostrar:

- adquisición de temperatura;
- procesamiento mediante microcontrolador;
- visualización;
- control automático de refrigeración;
- integración de sensores y actuadores.

---

## Versión para defensa final

La versión presentada corresponde a la implementación final con:

**ESP32 + DHT22 + OLED SH1106 + botón + LED + MOSFET + Peltier + ventiladores.**

El montaje de control se encuentra implementado en protoboard.

El commit o etiqueta correspondiente a la versión presentada debe indicarse aquí una vez cerrada la entrega:

`Versión final: PENDIENTE DE ETIQUETAR`
