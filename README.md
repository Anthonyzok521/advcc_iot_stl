# ADVCCOM-IoT-STL

**Advanced Community IoT System for Turning off Lights**

Proyecto sencillo con Arduino que muestra la temperatura del cuarto en una pantalla LCD y permite encender/apagar la luz con **dos palmadas**.

## Funcionalidades

- 🌡️ **Temperatura en tiempo real**: lee un sensor DHT11 cada 5 segundos y la muestra en una LCD 16x2.
- 👏 **Control por palmadas**: dos palmadas en menos de 2.5 segundos activan o desactivan el relé que controla la luz.
- 🔔 **Avisos sonoros**: el buzzer confirma cada cambio de estado y alerta si la lectura de temperatura falla.
- ⚡ **No bloqueante**: usa `millis()` en lugar de `delay()` para leer el sensor y detectar palmadas al mismo tiempo.

## Materiales

| Componente | Cantidad |
|---|---|
| Arduino UNO (o compatible) | 1 |
| Sensor de temperatura y humedad DHT11 | 1 |
| Módulo sensor de sonido (micrófono con salida digital) | 1 |
| Módulo relé de 5V | 1 |
| Pantalla LCD 16x2 con módulo I2C | 1 |
| Buzzer | 1 |
| Cables y protoboard | — |

## Conexiones

| Componente | Pin Arduino |
|---|---|
| DHT11 (DATA) | D2 |
| Sensor de sonido (DO) | D3 |
| Relé (IN) | D4 |
| Buzzer (+) | D11 |
| LCD I2C (SDA) | A4 |
| LCD I2C (SCL) | A5 |

Todos los módulos se alimentan con 5V y GND del Arduino.

### Diagrama de conexiones

```mermaid
flowchart LR
    subgraph Sensores
        DHT["🌡️ DHT11"]
        MIC["🎤 Sensor de sonido"]
    end

    ARD(["Arduino UNO"])

    subgraph Salidas
        LCD["📟 LCD 16x2 I2C"]
        RELAY["🔌 Módulo relé"]
        BUZ["🔔 Buzzer"]
    end

    LAMP["💡 Luz del cuarto<br/>(110V/220V AC)"]

    DHT -- "DATA → D2" --> ARD
    MIC -- "DO → D3" --> ARD
    ARD -- "D4 → IN" --> RELAY
    ARD -- "D11 → +" --> BUZ
    ARD -- "A4 → SDA<br/>A5 → SCL" --> LCD
    RELAY -- "COM / NO" --> LAMP
```

```
                  +-------------------+
   DHT11 DATA --->| D2             A4 |---> SDA  LCD 16x2 I2C
   MIC DO ------->| D3             A5 |---> SCL
                  |                   |
   Relé IN <------| D4                |
   Buzzer + <-----| D11               |
                  |                   |
   VCC módulos <--| 5V            GND |---> GND módulos (y buzzer -)
                  +-------------------+
                       Arduino UNO

   Relé:  COM ---- Fase de la red
          NO  ---- Lámpara ---- Neutro
```

> ⚠️ **Precaución:** el relé controla la luz del cuarto, que funciona con corriente alterna (110V/220V). Si no tienes experiencia con instalaciones eléctricas, pide ayuda a alguien que sí la tenga.

## Librerías necesarias

Instálalas desde el **Gestor de Librerías** del Arduino IDE:

- [LiquidCrystal I2C](https://github.com/johnrickman/LiquidCrystal_I2C) (Frank de Brabander)
- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library) (Adafruit) — también instala **Adafruit Unified Sensor** si te lo pide

## Instalación

1. Clona el repositorio:
   ```bash
   git clone https://github.com/Anthonyzok521/advcc_iot_stl.git
   ```
2. Abre `main/main.ino` en el Arduino IDE.
3. Instala las librerías indicadas arriba.
4. Selecciona tu placa y puerto, y sube el sketch.

## Uso

1. Al encender, la LCD muestra un mensaje de bienvenida y luego `STATUS: INACTIVE`.
2. En la segunda línea aparece `Get Temp...` hasta que se obtiene la primera lectura, y después `TEMP: XX.XC`.
3. **Da dos palmadas** (en menos de 2.5 s) para activar el relé → `STATUS: ACTIVE` y dos pitidos.
4. **Da dos palmadas de nuevo** para desactivarlo → `STATUS: INACTIVE` y un pitido.

Si la lectura del sensor falla o está fuera del rango de 10 °C a 40 °C, la pantalla muestra `ERR-TEMP` y el buzzer emite tres pitidos.

También puedes ver lo que pasa desde el **Monitor Serie** a 9600 baudios.

## Configuración

Puedes ajustar estos valores al inicio de `main.ino`:

| Constante | Valor por defecto | Descripción |
|---|---|---|
| `SLAP_WINDOW` | `2500` ms | Tiempo máximo entre la primera y la segunda palmada |
| `DEBOUNCE_MS` | `150` ms | Tiempo mínimo entre detecciones para evitar falsos positivos |
| `TEMP_INTERVAL` | `5000` ms | Cada cuánto se lee la temperatura |
| `ANIM_INTERVAL` | `500` ms | Velocidad de la animación "Get Temp..." |

Si la LCD no muestra nada, prueba con la dirección I2C `0x3F` en lugar de `0x27`. Si el sensor de sonido se activa solo o no detecta las palmadas, ajusta la sensibilidad con el potenciómetro del módulo.

## Autor

**Anthony Carrillo** — Advanced Community

## Licencia

Este proyecto está bajo la licencia MIT. Consulta el archivo [LICENSE](LICENSE) para más detalles.
