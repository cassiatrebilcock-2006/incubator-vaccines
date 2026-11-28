# Datasheets de componentes

Esta carpeta contiene la documentación técnica de los principales componentes utilizados durante la implementación final del proyecto **Incubator Vaccines**.

Los datasheets se conservan como referencia para verificar características eléctricas, rangos de operación, conexiones y condiciones de uso de los componentes.

## Componentes principales

### ESP32-WROOM-32 / ESP32 DevKit V1

Microcontrolador utilizado como unidad principal de adquisición, procesamiento y control.

Funciones utilizadas en el proyecto:

- Lectura del sensor de temperatura.
- Comunicación I2C con pantalla OLED.
- Lectura del botón de control.
- Control del LED indicador.
- Control del módulo MOSFET.

Archivo recomendado:

`ESP32-WROOM-32_Datasheet.pdf`

Fabricante: Espressif Systems.

---

### DHT22 / AM2302

Sensor utilizado para medir la temperatura interior del cooler.

Conexiones utilizadas:

- VCC → 3,3 V
- GND → GND
- OUT → GPIO4

Archivo recomendado:

`DHT22_AM2302_Datasheet.pdf`

---

### OLED SH1106 128x64

Pantalla utilizada para visualizar la temperatura interior del cooler.

Comunicación utilizada: I2C.

Conexiones:

- VCC → 3,3 V
- GND → GND
- SDA → GPIO21
- SCL/SCK → GPIO22

Archivo recomendado:

`SH1106_Datasheet.pdf`

---

### Celda Peltier TEC1-12706

Elemento termoeléctrico utilizado para producir el enfriamiento del cooler.

La Peltier pertenece a la etapa de potencia y no es alimentada directamente desde el ESP32.

Archivo recomendado:

`TEC1-12706_Datasheet.pdf`

---

### Módulo MOSFET XY-MOS D4184

Módulo de conmutación de potencia utilizado para controlar la celda Peltier y los ventiladores.

El módulo utiliza dos MOSFET N-channel D4184/AOD4184A en paralelo.

Conexiones utilizadas:

- VIN+ → alimentación positiva de 12 V
- VIN- → negativo de alimentación
- OUT+ → positivo hacia Peltier y ventiladores
- OUT- → retorno conmutado hacia Peltier y ventiladores
- TRIG/PWM → GPIO27 del ESP32
- GND → GND de referencia del ESP32

Archivo recomendado:

XY-MOS_D4184_Module.pdf
AOD4184A_Datasheet.pdf

---

## Nota

Los documentos almacenados en esta carpeta corresponden a documentación técnica de referencia de los fabricantes o proveedores de los componentes.

Para la versión presentada, los componentes centrales son:

**ESP32 + DHT22 + OLED SH1106 + MOSFET + Peltier TEC1-12706 + ventiladores.**
