# Bitácora del proyecto

## Proyecto: Incubator Vaccines

Este documento resume la evolución técnica del proyecto, desde el diseño inicial de la electrónica y la PCB hasta la versión final funcional presentada.

---

## 1. Diseño inicial

La primera versión del sistema fue planteada utilizando un **ESP32 DevKit V1** como unidad principal de control.

El sistema incluía:

- Dos sensores de temperatura DS18B20.
- Pantalla OLED.
- LED indicador.
- Módulo MOSFET externo.
- Celda Peltier TEC1-12706.
- Ventiladores.
- Batería AGM de 12 V y 5 Ah.
- Convertidor Buck de 12 V a 5 V.
- PCB diseñada en KiCad.

La lógica inicial consideraba utilizar los sensores DS18B20 para medir la temperatura del cooler y, mediante el ESP32, activar o desactivar el sistema de refrigeración.

---

## 2. Diseño y fabricación de la PCB

Se diseñó una PCB en KiCad considerando las restricciones de fabricación mediante CNC.

Durante esta etapa se trabajó en:

- distribución de componentes;
- ruteo de pistas;
- conexión del ESP32;
- integración de sensores;
- conexión de pantalla OLED;
- conexión de LED;
- interfaz hacia MOSFET;
- alimentación del sistema.

La PCB fue fabricada y posteriormente se realizó el montaje y soldadura de los componentes.

Los archivos correspondientes a esta etapa se mantienen en:

`electronica/kicad/`

Los archivos de fabricación se encuentran en:

`electronica/outputs/`

Entre estos archivos se conservan:

- archivos KiCad;
- BOM;
- Gerbers;
- Drill;
- STEP;
- archivos de fabricación asociados a la revisión de la PCB.

---

## 3. Problemas encontrados en la PCB

Durante las pruebas de integración se detectaron problemas en la **distribución del voltaje de la PCB**.

Algunos componentes no recibían correctamente la alimentación necesaria, dificultando el funcionamiento estable del sistema.

Se realizaron mediciones y pruebas individuales del ESP32 y de las líneas de alimentación para identificar el origen de las fallas.

Aunque la PCB se conserva como parte importante del proceso de diseño, se decidió no utilizarla como montaje final.

---

## 4. Cambio de PCB a protoboard

Para simplificar el sistema y facilitar la detección de fallas, la electrónica de control fue trasladada a una **protoboard**.

Este cambio permitió:

- comprobar cada conexión de manera independiente;
- reemplazar componentes con mayor facilidad;
- reducir problemas asociados a soldaduras;
- simplificar las pruebas;
- obtener un montaje funcional dentro del tiempo disponible.

La versión final presentada utiliza protoboard como soporte de la electrónica de control.

---

## 5. Cambio de sensores de temperatura

La propuesta inicial utilizaba dos sensores **DS18B20**.

Durante las pruebas, estos sensores presentaron problemas de detección y estabilidad.

A pesar de comprobar que recibían alimentación, el ESP32 no lograba detectarlos de forma confiable.

Por esta razón se decidió reemplazarlos por un único sensor **DHT22**.

La conexión utilizada finalmente fue:

- VCC → 3,3 V.
- GND → GND.
- OUT → GPIO4 del ESP32.

El firmware también fue modificado para trabajar con la biblioteca correspondiente al DHT22.

---

## 6. Eliminación del convertidor Buck

Originalmente, la batería de 12 V alimentaría tanto la etapa de refrigeración como el ESP32.

Para esto se utilizaría un convertidor Buck de 12 V a 5 V.

Durante las pruebas se decidió eliminar este componente para reducir la complejidad y los posibles puntos de falla.

La versión final utiliza dos etapas de alimentación separadas:

### Etapa de control

El ESP32 se alimenta mediante USB desde un computador.

El ESP32 entrega 3,3 V a los componentes electrónicos que lo requieren, principalmente:

- DHT22.
- Pantalla OLED.

### Etapa de potencia

La batería AGM de 12 V y 5 Ah alimenta exclusivamente:

- celda Peltier;
- ventiladores;
- etapa de potencia controlada mediante MOSFET.

Ambas etapas comparten una referencia GND para permitir el control del MOSFET desde el ESP32.

La corriente requerida por la Peltier y los ventiladores no circula por el ESP32.

---

## 7. Reubicación de la batería

En una etapa inicial la batería se encontraba dentro del cooler.

Durante las pruebas se observó que la batería podía influir en la temperatura interior del sistema.

Para reducir esta interferencia térmica, la batería se trasladó al exterior.

La batería se conecta a la etapa de potencia mediante **pinzas caimán**.

Después de esta modificación, el sistema logró recuperar de mejor manera el rango de temperatura durante las pruebas.

---

## 8. Arquitectura final

La arquitectura final utiliza los siguientes componentes:

- ESP32 DevKit V1.
- Sensor DHT22.
- OLED SH1106 de 1,30", 128 × 64.
- Interruptor físico.
- LED verde.
- Resistencia de 220 Ω.
- Módulo MOSFET XY-MOS.
- Peltier TEC1-12706.
- Disipadores.
- Ventiladores.
- Batería AGM de 12 V y 5 Ah.
- Pinzas caimán.
- Protoboard.
- Plumavit y acumuladores de frío.

La arquitectura general puede representarse como:

```text
DHT22 + interruptor
        │
        ▼
      ESP32
        │
        ├── OLED
        ├── LED
        └── MOSFET
              │
              ▼
      Peltier + ventiladores
```

---

## 9. Conexiones finales

Las conexiones principales del ESP32 son:

| Componente | Pin |
|---|---:|
| DHT22 | GPIO4 |
| OLED SDA | GPIO21 |
| OLED SCL | GPIO22 |
| LED | GPIO25 |
| Interruptor | GPIO26 |
| MOSFET | GPIO27 |

### LED

La conexión final utiliza:

```text
GPIO25 → resistencia 220 Ω → LED → GND
```

### Interruptor

El interruptor está conectado entre:

```text
GPIO26 → interruptor → GND
```

El firmware utiliza `INPUT_PULLUP`.

### MOSFET

La señal de control se entrega mediante:

```text
GPIO27 → TRIG/PWM del MOSFET
```

El módulo funciona mediante control ON/OFF en la versión final.

---

## 10. Firmware final

El firmware final se encuentra en:

`firmware/cooler_vacunas_final.ino`

El código fue simplificado para facilitar su comprensión y defensa técnica.

La lógica principal es:

```text
Temperatura > 8 °C
→ Refrigeración ON

Temperatura < 8 °C
→ Refrigeración OFF

Temperatura = 8 °C
→ Mantiene el estado anterior
```

Si el interruptor mantiene el sistema deshabilitado, la refrigeración permanece apagada independientemente de la temperatura.

Si el sensor entrega una lectura inválida, el sistema desactiva la señal hacia el MOSFET y el LED.

---

## 11. Pantalla OLED

La OLED muestra:

- temperatura interior;
- estado del sistema de refrigeración.

Ejemplo:

```text
TEMP INTERIOR

7.6 C

Enfriamiento: OFF
```

Cuando la refrigeración se encuentra activada:

```text
TEMP INTERIOR

10.2 C

Enfriamiento: ON
```

Si el sensor falla, la OLED muestra:

```text
ERROR SENSOR
```

---

## 12. Monitor Serial

El Monitor Serial funciona a **115200 baudios**.

Permite visualizar:

- estado general del sistema;
- estado de la salida de refrigeración;
- temperatura interior.

Ejemplo:

```text
Sistema: ON | Enfriamiento: ON | Temperatura: 10.2 C
```

El mensaje `Enfriamiento: ON` representa que el ESP32 está enviando una orden de activación hacia el MOSFET.

No corresponde a una medición independiente de corriente ni confirma directamente el giro del ventilador o el enfriamiento físico.

---

## 13. Prueba experimental final

Se realizó una comparación entre las mediciones del DHT22 y un termómetro de referencia.

La prueba tuvo una duración aproximada de **340 segundos**, equivalentes a 5 minutos y 40 segundos.

Resultados aproximados:

| Indicador | Resultado |
|---|---:|
| Temperatura inicial | 6,5 °C |
| Temperatura máxima | 8,6 °C |
| Temperatura final | 7,8 °C |
| Diferencia máxima visual | 0,3 °C |
| Duración | 340 s |

Ambas mediciones mostraron un comportamiento similar.

La temperatura continuó aumentando brevemente después de superar los 8 °C, lo que se interpreta como parte de la inercia térmica del sistema.

Posteriormente, la refrigeración permitió reducir la temperatura hasta regresar al rango objetivo durante la prueba.

Estos valores corresponden a estimaciones visuales del gráfico experimental.

---

## 14. Estado final del proyecto

La versión final presentada corresponde a un prototipo funcional montado en protoboard.

### Funcionalidades logradas

- Medición real de temperatura mediante DHT22.
- Visualización de temperatura mediante OLED.
- Visualización del estado de refrigeración.
- Encendido y apagado lógico mediante interruptor.
- Control automático de refrigeración.
- Control mediante MOSFET.
- Activación de Peltier y ventiladores.
- LED indicador.
- Monitor Serial para diagnóstico.
- Protección ante error de lectura del sensor.

---

## 15. Principales modificaciones respecto al diseño inicial

Durante el desarrollo se realizaron los siguientes cambios:

1. PCB → protoboard.
2. Dos DS18B20 → un DHT22.
3. Eliminación del convertidor Buck.
4. Alimentación del ESP32 mediante USB.
5. Batería destinada exclusivamente a la refrigeración.
6. Reubicación de la batería al exterior del cooler.
7. Simplificación del firmware.
8. Cambio de la resistencia del LED a 220 Ω.
9. Incorporación de estado de refrigeración en OLED.
10. Incorporación de información de estado en Monitor Serial.

Estos cambios fueron realizados a partir de problemas detectados durante las pruebas y forman parte del proceso de iteración del diseño.

---

## 16. Limitaciones actuales

El prototipo corresponde a una implementación académica y no a un dispositivo médico certificado.

Las principales limitaciones actuales son:

- dependencia de una fuente USB para alimentar el ESP32;
- autonomía limitada de la batería;
- montaje de electrónica en protoboard;
- un único sensor de temperatura;
- medición de temperatura del aire interior y no directamente sobre las vacunas;
- necesidad de proteger y fijar la batería externa;
- falta de pruebas prolongadas de transporte;
- falta de validación en distintas condiciones ambientales;
- ausencia de histéresis en el control de temperatura.

---

## 17. Mejoras futuras

En futuras versiones se propone:

- fabricar una PCB corregida;
- recuperar la alimentación autónoma mediante convertidor Buck;
- incorporar histéresis;
- mejorar el aislamiento;
- incorporar más sensores;
- implementar alarmas;
- guardar registros históricos de temperatura;
- realizar pruebas prolongadas de autonomía;
- evaluar el comportamiento térmico bajo distintas condiciones ambientales.

---

## 18. Versión final documentada

La versión final actual utiliza:

**ESP32 + DHT22 + OLED SH1106 + interruptor + LED + MOSFET + Peltier + ventiladores + batería AGM de 12 V y 5 Ah.**

La electrónica de control se encuentra implementada en protoboard.

La alimentación del ESP32 se realiza mediante USB.

La batería alimenta exclusivamente la etapa de refrigeración.

La versión correspondiente debe etiquetarse como:

`v1.2-defensa-final`
