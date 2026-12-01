# Incubator Vaccines

Proyecto desarrollado para el curso **Electrónica para Ingeniería Biomédica**, orientado al desarrollo de un sistema electrónico de monitoreo y control térmico para un cooler destinado al transporte y conservación de vacunas.

El sistema utiliza un **ESP32 DevKit V1** como unidad principal de control. La temperatura interior es medida mediante un sensor **DHT22** y mostrada en una pantalla **OLED SH1106**.

Cuando la temperatura supera los **8 °C**, el ESP32 envía una señal de control a un módulo MOSFET que activa la celda Peltier, los ventiladores y el LED indicador.

La versión final presentada corresponde a un prototipo funcional montado en **protoboard**.

---

## Estado del proyecto

### Versión presentada

La versión utilizada para la defensa final incorpora:

- ESP32 DevKit V1.
- Sensor de temperatura DHT22.
- Pantalla OLED SH1106 de 1,30", 128 × 64 píxeles.
- Interruptor físico de encendido y apagado lógico.
- LED verde indicador del sistema de refrigeración.
- Resistencia de 220 Ω para limitar la corriente del LED.
- Módulo MOSFET XY-MOS.
- Celda Peltier TEC1-12706.
- Disipadores y ventiladores.
- Batería AGM de 12 V y 5 Ah.
- Pinzas caimán para la conexión de la batería.
- Montaje electrónico de control mediante protoboard.
- Aislamiento interior mediante plumavit.

### Funciones implementadas

- Medición de temperatura interior del cooler.
- Visualización de temperatura mediante OLED.
- Visualización del estado de refrigeración.
- Habilitación y deshabilitación lógica mediante interruptor.
- Activación automática del sistema de refrigeración.
- Control de Peltier y ventiladores mediante MOSFET.
- Indicador LED cuando la refrigeración está activa.
- Protección ante una lectura inválida del sensor.
- Información de diagnóstico mediante Monitor Serial.

---

## Objetivo del sistema

El proyecto busca contribuir a la conservación de la cadena de frío durante el transporte de vacunas.

El prototipo utiliza dos mecanismos complementarios:

- **Sistema pasivo:** plumavit y acumuladores de frío.
- **Sistema activo:** celda Peltier y ventiladores.

El sistema activo funciona como respaldo cuando la temperatura supera los **8 °C**, evitando que la refrigeración eléctrica permanezca encendida constantemente.

---

## Evolución del proyecto

Inicialmente se diseñó y fabricó una PCB que integraba:

- ESP32 DevKit V1.
- Dos sensores DS18B20.
- Pantalla OLED.
- LED.
- Convertidor Buck.
- Interfaz hacia módulo MOSFET.
- Alimentación mediante batería AGM de 12 V.

Durante las pruebas de integración se detectaron problemas en la distribución de voltaje de la PCB, lo que dificultaba el funcionamiento correcto de algunos componentes.

Por esta razón se decidió utilizar una **protoboard** para la versión final, facilitando las conexiones, la detección de fallas y la obtención de un montaje funcional.

Los archivos KiCad de la PCB se mantienen en el repositorio como evidencia del proceso de diseño e iteración.

También se realizaron los siguientes cambios:

### Cambio de sensores

Los dos sensores DS18B20 inicialmente considerados presentaron problemas de detección y estabilidad.

Se reemplazaron por un único sensor **DHT22**, adaptando las conexiones y el firmware.

### Eliminación del convertidor Buck

Inicialmente el convertidor Buck reduciría los 12 V de la batería a 5 V para alimentar el ESP32.

Este componente fue eliminado para simplificar el circuito y reducir puntos de falla.

Actualmente el ESP32 se alimenta mediante USB desde un computador.

### Reubicación de la batería

Durante las pruebas se observó que la batería ubicada dentro del cooler generaba calor e influía en la temperatura interior.

Por esta razón se trasladó al exterior del prototipo.

La evolución completa del proyecto se encuentra documentada en:

`docs/bitacora.md`

---

## Arquitectura final

El sistema puede dividirse en tres etapas:

```text
ENTRADA
DHT22 + interruptor
        │
        ▼
PROCESAMIENTO
      ESP32
        │
        ▼
SALIDA
OLED + LED + MOSFET
              │
              ▼
      Peltier + ventiladores
```

El DHT22 mide la temperatura interior.

El ESP32 procesa la información y decide si debe activar o desactivar la refrigeración.

La OLED muestra la temperatura y el estado del enfriamiento.

El MOSFET permite controlar la etapa de potencia sin que la corriente requerida por la Peltier y los ventiladores circule a través del ESP32.

---

## Alimentación eléctrica

La versión final utiliza **dos etapas de alimentación independientes**.

### Etapa de control

```text
Computador
   │
USB 5 V
   │
   ▼
 ESP32
   │
   └── 3,3 V
       ├── DHT22
       └── OLED
```

El ESP32 se alimenta mediante USB desde un computador.

Desde el ESP32 se proporcionan los **3,3 V** utilizados por los componentes electrónicos que requieren esta tensión.

### Etapa de potencia

```text
Batería AGM
  12 V / 5 Ah
      │
      ▼
    MOSFET
      │
      ▼
Peltier + ventiladores
```

La batería de 12 V alimenta exclusivamente el sistema de refrigeración.

La conexión de la batería se realiza mediante **pinzas caimán**.

La etapa de control y la etapa de potencia comparten una referencia de **GND** para que la señal enviada desde el ESP32 al MOSFET tenga una referencia común.

La corriente de potencia de la Peltier y los ventiladores no circula por el ESP32.

---

## Conexiones del ESP32

| Componente | Pin ESP32 | Función |
|---|---:|---|
| DHT22 | GPIO4 | Datos digitales |
| OLED SDA | GPIO21 | Datos I²C |
| OLED SCL | GPIO22 | Reloj I²C |
| LED | GPIO25 | Salida digital |
| Interruptor | GPIO26 | Entrada digital |
| MOSFET | GPIO27 | Señal de control |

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
OLED SCL → GPIO22
```

### Interruptor

```text
Interruptor → GPIO26
Interruptor → GND
```

El firmware utiliza `INPUT_PULLUP`, por lo que no se requiere una resistencia pull-up externa.

El interruptor habilita o deshabilita el funcionamiento lógico del sistema.

### LED

```text
GPIO25 → resistencia 220 Ω → LED → GND
```

El LED verde se enciende cuando el sistema de refrigeración está activado.

### MOSFET

```text
GPIO27 → TRIG/PWM del MOSFET
GND ESP32 → GND de control del MOSFET
```

Aunque el módulo admite control PWM, la versión final utiliza un control simple **ON/OFF**.

---

## Funcionamiento del sistema de refrigeración

### Celda Peltier

La celda Peltier TEC1-12706 utiliza el efecto termoeléctrico para generar una diferencia de temperatura entre sus dos caras.

Una cara absorbe calor desde el interior del cooler mientras la otra lo libera hacia el exterior.

Los disipadores y ventiladores permiten retirar el calor generado en la cara caliente.

### MOSFET

El MOSFET funciona como un interruptor electrónico de potencia.

Recibe una señal desde el ESP32 y permite o interrumpe el paso de corriente desde la batería hacia la Peltier y los ventiladores.

Esto es necesario porque el ESP32 no puede suministrar directamente la corriente requerida por el sistema de refrigeración.

---

## Control de temperatura

El firmware utiliza un umbral de **8 °C**.

La lógica final es:

```text
Temperatura > 8 °C
→ Refrigeración ON

Temperatura < 8 °C
→ Refrigeración OFF

Temperatura = 8 °C
→ Mantiene el estado anterior
```

Cuando la refrigeración está activa:

- MOSFET: ON
- Peltier: ON
- Ventiladores: ON
- LED: ON

Cuando la refrigeración está desactivada:

- MOSFET: OFF
- Peltier: OFF
- Ventiladores: OFF
- LED: OFF

Si el sistema general está deshabilitado mediante el interruptor, la refrigeración permanece apagada independientemente de la temperatura.

Si el DHT22 entrega una lectura inválida, el ESP32 desactiva el MOSFET y el LED como medida de seguridad.

---

## Pantalla OLED

La pantalla muestra:

- temperatura interior;
- estado de la refrigeración.

Ejemplo:

```text
TEMP INTERIOR

7.6 C

Enfriamiento: OFF
```

Cuando el ESP32 ordena activar la refrigeración:

```text
TEMP INTERIOR

10.2 C

Enfriamiento: ON
```

Si existe un error de lectura:

```text
ERROR SENSOR
```

---

## Monitor Serial

El Monitor Serial funciona a:

```text
115200 baudios
```

Permite observar:

- estado general del sistema;
- estado de la salida de refrigeración;
- temperatura interior.

Ejemplo:

```text
Sistema: ON | Enfriamiento: ON | Temperatura: 10.2 C
```

El estado:

```text
Enfriamiento: ON
```

indica que el ESP32 está enviando una **orden de activación** hacia el MOSFET.

No corresponde a una medición independiente de corriente ni permite verificar directamente que el ventilador o la Peltier estén funcionando físicamente.

---

## Firmware

El código utilizado se encuentra en:

`firmware/cooler_vacunas_final.ino`

### Entorno

Arduino IDE.

### Placa

ESP32 DevKit V1.

### Bibliotecas utilizadas

- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- Adafruit GFX Library
- Adafruit SH110X

También se requiere instalar:

- ESP32 by Espressif Systems

---

## Compilación y carga

1. Abrir `firmware/cooler_vacunas_final.ino`.
2. Conectar el ESP32 mediante USB.
3. Seleccionar:

```text
ESP32 Dev Module
```

4. Seleccionar el puerto COM correspondiente.
5. Instalar las bibliotecas necesarias.
6. Compilar el programa.
7. Cargar el firmware.
8. Abrir el Monitor Serial a 115200 baudios.

---

## Comprobación inicial

1. Alimentar el ESP32 mediante USB.
2. Verificar que la OLED muestre la temperatura.
3. Conectar la batería AGM de 12 V a la etapa de refrigeración mediante las pinzas caimán.
4. Activar el sistema mediante el interruptor.
5. Comprobar el estado en el Monitor Serial.

Si:

```text
Temperatura > 8 °C
```

el sistema debe activar:

- MOSFET;
- Peltier;
- ventiladores;
- LED.

Si:

```text
Temperatura < 8 °C
```

debe desactivar estos elementos.

---

## Prueba experimental

Se comparó la temperatura registrada por el DHT22 con un termómetro de referencia durante aproximadamente **340 segundos**.

Resultados aproximados:

| Indicador | Resultado |
|---|---:|
| Temperatura inicial | 6,5 °C |
| Temperatura máxima | 8,6 °C |
| Temperatura final | 7,8 °C |
| Diferencia máxima visual | 0,3 °C |
| Duración | 340 s |

Ambas mediciones presentaron un comportamiento similar.

Después de superar los 8 °C, la temperatura continuó aumentando brevemente, comportamiento compatible con la inercia térmica del sistema.

Posteriormente la refrigeración logró disminuir la temperatura hasta retornar al rango objetivo durante la prueba realizada.

Estos valores corresponden a estimaciones visuales del gráfico experimental y no a datos extraídos directamente desde una planilla original.

---

## Estructura del repositorio

```text
incubator-vaccines/
│
├── README.md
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

Durante una etapa previa del proyecto se diseñó y fabricó una PCB mediante KiCad.

Los archivos originales se conservan en:

`electronica/kicad/`

Los archivos de fabricación, BOM, Gerbers, Drill y STEP se encuentran en:

`electronica/outputs/`

La PCB fabricada presentó problemas de distribución de voltaje durante la etapa de integración.

Por esta razón la versión final fue implementada mediante protoboard.

La PCB y sus archivos se mantienen en el repositorio para documentar el proceso de diseño, fabricación y evolución del proyecto.

---

## Software externo

El proyecto no requiere una aplicación externa ni conexión a internet.

Toda la lógica de adquisición, procesamiento, visualización y control se ejecuta directamente en el ESP32.

---

## Limitaciones

El sistema corresponde a un **prototipo académico funcional** y no a un dispositivo médico certificado.

Las principales limitaciones actuales son:

- Dependencia de un computador o fuente USB para alimentar el ESP32.
- Autonomía limitada de la batería.
- Electrónica de control montada en protoboard.
- Necesidad de proteger y fijar adecuadamente la batería externa.
- Necesidad de comprobar que la batería no presente calentamiento excesivo.
- Un único sensor de temperatura.
- Medición de temperatura del interior del cooler y no directamente de las vacunas.
- Falta de validación durante traslados prolongados.
- Falta de pruebas bajo distintas condiciones ambientales.
- Posibilidad de conmutaciones frecuentes alrededor de los 8 °C debido a la ausencia de histéresis.

---

## Mejoras futuras

En futuras versiones se podría:

- fabricar una PCB corregida;
- recuperar una alimentación autónoma mediante convertidor Buck;
- incorporar histéresis al control térmico;
- mejorar el aislamiento;
- aumentar la cantidad de sensores;
- incorporar alarmas;
- almacenar registros de temperatura;
- realizar pruebas de autonomía de mayor duración;
- realizar pruebas de estabilidad térmica en diferentes condiciones ambientales.

---

## Versión para defensa final

La versión presentada utiliza:

**ESP32 + DHT22 + OLED SH1106 + interruptor + LED + MOSFET + Peltier + ventiladores + batería AGM 12 V 5 Ah.**

La electrónica de control se encuentra montada en protoboard.

La alimentación del ESP32 se realiza mediante USB y la batería de 12 V alimenta exclusivamente la etapa de refrigeración.

`Versión actual: pendiente de etiquetar como v1.2-defensa-final`
