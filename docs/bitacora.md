# Bitácora del proyecto

## Proyecto: Cooler para transporte y conservación de vacunas

Este documento resume la evolución técnica del proyecto, desde el diseño inicial de la electrónica y la PCB hasta la versión final funcional presentada.

## 1. Diseño inicial

La primera versión del sistema fue planteada utilizando un ESP32 DevKit V1 como unidad principal de control.

El sistema incluía:

- Dos sensores de temperatura DS18B20.
- Pantalla OLED.
- LED indicador.
- Módulo MOSFET externo.
- Celda Peltier TEC1-12706.
- Ventiladores.
- Batería AGM de 12 V.
- Convertidor buck de 12 V a 5 V.
- PCB diseñada en KiCad.

La lógica inicial consideraba utilizar los sensores DS18B20 para medir la temperatura interna de un liquido equivalente al de las vacunas del cooler y, mediante el ESP32, activar o desactivar el sistema de enfriamiento.

## 2. Diseño y fabricación de la PCB

Se diseñó una PCB en KiCad considerando las restricciones de fabricación mediante CNC.

Se utilizaron principalmente componentes through-hole y se priorizó el ruteo mediante la capa B.Cu.

La PCB fue fabricada y posteriormente se realizó el montaje y soldadura de los componentes.

Durante esta etapa se realizaron distintas revisiones y modificaciones del diseño, incluyendo cambios en el footprint del ESP32 y ajustes en las conexiones.

Los archivos correspondientes a esta etapa se mantienen dentro de:

`electronica/kicad/`

y:

`electronica/outputs/`

Estos archivos se conservan como evidencia del proceso de diseño y fabricación del proyecto.

## 3. Problemas durante la integración

Durante las pruebas de integración se encontraron dificultades relacionadas con la alimentación y la detección de los sensores DS18B20.

Se comprobó que el ESP32 funcionaba correctamente de forma independiente y que podía ser programado mediante Arduino IDE.

También se verificó el funcionamiento de la pantalla OLED.

Sin embargo, los sensores DS18B20 no fueron detectados de manera confiable durante las pruebas finales.

Además, la integración de la batería de 12 V y del convertidor buck aumentaba la complejidad del sistema y generaba más puntos de falla durante el montaje.

## 4. Simplificación del sistema

Debido a los problemas encontrados y considerando la necesidad de obtener un prototipo funcional y estable para la demostración final, se decidió simplificar la arquitectura.

La versión final pasó a utilizar:

- ESP32 DevKit V1.
- Un sensor de temperatura DHT22.
- Pantalla OLED SH1106.
- Botón de encendido y apagado lógico.
- LED indicador.
- Módulo MOSFET externo.
- Celda Peltier.
- Ventiladores.
- Montaje de control mediante protoboard.

La batería y el convertidor buck dejaron de formar parte de la etapa de control del ESP32.

El ESP32 se alimenta mediante USB, mientras que la etapa de potencia de la Peltier y los ventiladores utiliza alimentación de 12 V independiente.

## 5. Cambio de sensor de temperatura

Los sensores DS18B20 fueron reemplazados por un sensor DHT22.

El DHT22 permitió realizar una lectura estable de la temperatura interior del cooler.

La conexión utilizada fue:

- VCC → 3,3 V.
- GND → GND.
- OUT → GPIO4 del ESP32.

La lectura del sensor se realiza directamente desde el firmware mediante la biblioteca DHT.

## 6. Pantalla OLED

La pantalla utilizada corresponde a una OLED SH1106 de 128 × 64 píxeles.

La comunicación se realiza mediante I2C:

- SDA → GPIO21.
- SCL → GPIO22.
- VCC → 3,3 V.
- GND → GND.

La pantalla muestra de forma simple la temperatura interior medida por el DHT22.

## 7. Control del sistema de enfriamiento

El sistema de enfriamiento está compuesto por:

- Celda Peltier.
- Ventiladores.
- Módulo MOSFET externo.

El ESP32 controla el MOSFET mediante GPIO27.

La lógica final utiliza histéresis:

- Si la temperatura alcanza o supera 8 °C, se activa el enfriamiento.
- Si la temperatura disminuye hasta 5 °C o menos, se desactiva el enfriamiento.

Esto evita que el sistema se encienda y apague continuamente alrededor de un único valor de temperatura.

## 8. Botón de control

El botón se conecta al GPIO26 del ESP32 utilizando `INPUT_PULLUP`.

Cada pulsación alterna el estado lógico del sistema entre encendido y apagado.

Cuando el sistema está apagado, el enfriamiento se mantiene desactivado independientemente de la temperatura detectada.

## 9. LED indicador

El LED se conecta al GPIO25 mediante una resistencia limitadora de corriente.

El LED se enciende cuando el sistema de enfriamiento está activo y se apaga cuando la Peltier y los ventiladores están desactivados.

## 10. Firmware final

El firmware final se encuentra en:

`firmware/cooler_vacunas_final.ino`

Este programa realiza las siguientes funciones:

1. Lee la temperatura mediante el DHT22.
2. Muestra la temperatura en la pantalla OLED.
3. Detecta las pulsaciones del botón.
4. Decide cuándo activar o desactivar el enfriamiento.
5. Controla el módulo MOSFET.
6. Controla el LED indicador.
7. Desactiva el enfriamiento en caso de lectura inválida del sensor.
8. Envía información de diagnóstico mediante el Monitor Serial.

## 11. Versión final presentada

La versión final presentada corresponde a un prototipo funcional montado en protoboard.

La PCB fabricada se mantiene dentro del repositorio como parte del proceso de desarrollo, pero no corresponde al montaje utilizado en la demostración final.

Esta decisión permitió simplificar la integración, reducir puntos de falla y mantener las funciones principales del sistema:

- Medición real de temperatura.
- Visualización en pantalla.
- Encendido y apagado mediante botón.
- Activación automática del sistema de enfriamiento.
- Indicador visual mediante LED.
- Control mediante ESP32.

## 12. Estado final

### Funcional

- Lectura de temperatura mediante DHT22.
- Visualización mediante OLED.
- Control mediante ESP32.
- Botón de encendido/apagado lógico.
- LED indicador.
- Control del MOSFET.
- Activación de Peltier y ventiladores.
- Control automático mediante umbrales de temperatura.

### Modificaciones respecto al diseño inicial

- Se reemplazaron los DS18B20 por DHT22.
- Se simplificó el sistema de alimentación del ESP32.
- Se descartó el uso final de la PCB fabricada.
- El montaje final de control se realizó en protoboard.
- Se mantuvo la etapa de potencia externa mediante MOSFET.
