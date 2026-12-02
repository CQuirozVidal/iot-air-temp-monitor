# IoT Air & Temp Monitor

![ESP8266](https://img.shields.io/badge/ESP8266-NodeMCU-E7352C?logo=espressif&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-Arduino-F5822A?logo=platformio&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![MQTT](https://img.shields.io/badge/MQTT-Mosquitto-3C5280?logo=eclipsemosquitto&logoColor=white)

Monitor de temperatura, humedad y calidad del aire con un NodeMCU ESP8266. Evalúa si la habitación está en buen estado, muestra las lecturas en una pantalla OLED, indica el estado de la conexión con un LED RGB, sirve un dashboard web en la red local y publica cada lectura por MQTT.

## Arquitectura

```mermaid
flowchart LR
    subgraph Sensores
        DHT[DHT22<br/>temperatura y humedad]
        MQ[MQ135<br/>calidad del aire]
    end

    subgraph ESP8266
        S[Sensors]
        M((main))
        W[WifiLink]
        WEB[WebDashboard]
        MQTT[MqttPublisher]
    end

    subgraph Salidas
        OLED[OLED 128x32]
        LED[LED RGB]
        PHONE[Navegador<br/>celular o PC]
        BROKER[(Mosquitto)]
    end

    DHT --> S
    MQ --> S
    S --> M
    M --> OLED
    W -- estado --> M
    M --> LED
    M --> WEB
    M --> MQTT
    WEB -- "HTTP / y /api" --> PHONE
    MQTT -- "MQTT :1883" --> BROKER
```

## Inicio rápido

1. Copia las credenciales de ejemplo y complétalas con una red WiFi de **2.4 GHz** y la IP del equipo que ejecutará el broker:

   ```powershell
   Copy-Item include/secrets.example.h include/secrets.h
   ```

2. Levanta el broker MQTT (requiere Docker):

   ```powershell
   docker compose -f broker/docker-compose.yml up -d
   ```

3. Sube la página web a la memoria flash (LittleFS):

   ```powershell
   pio run --target uploadfs
   ```

4. Sube el firmware:

   ```powershell
   pio run --target upload
   ```

5. Abre el dashboard desde un dispositivo en la misma red: `http://monitor-ambiente.local`, o la IP que muestra la OLED al conectarse.

> Cierra el monitor serie antes de subir: ocupa el puerto COM.
>
> Para que el ESP8266 llegue al broker, ambos deben estar en la misma red y el firewall debe permitir el puerto 1883.

## Hardware

| Componente | Pin NodeMCU | Notas |
|------------|-------------|-------|
| DHT22 (DATA) | D5 | Pull-up de 10k entre DATA y 3V3. Alimentado a 3V3. |
| MQ135 (AO) | A0 | Divisor 10k / 20k para bajar 5 V a 3.3 V. Alimentado a Vin (5 V). |
| OLED SSD1306 128x32 | SDA = D2, SCL = D1 | I2C, dirección `0x3C`. Alimentada a 3V3. |
| LED RGB KY-016 | R = D0, G = D6, B = D7 | Cátodo común. |

![Diagrama de conexiones](docs/wiring.svg)

D3 y D4 no se usan para el DHT22: son pines de arranque con pull-up integrada y deforman la señal.

## Calidad de la habitación

Cada variable se evalúa por separado y el estado general es **el peor de las tres**. El dispositivo indica además cuál lo causa, por ejemplo "Regular · temperatura".

| Variable | Buena | Regular | Mala |
|----------|-------|---------|------|
| CO₂ | ≤ 800 ppm | 800 a 1200 ppm | > 1200 ppm |
| Temperatura | 20 a 26 °C | 18 a 20 °C o 26 a 28 °C | fuera de esos rangos |
| Humedad relativa | 40 a 60 % | 30 a 40 % o 60 a 70 % | fuera de esos rangos |

Son rangos de confort interior habituales. Se pueden ajustar en `include/config.h`.

## Estado del LED

```mermaid
stateDiagram-v2
    direction LR
    [*] --> Conectando
    Conectando --> Local: obtiene IP
    Conectando --> SinSenal: 15 s sin conectar
    SinSenal --> Conectando: reintento cada 30 s
    Local --> Conectando: pierde la red

    Conectando: Azul parpadeando
    Local: Azul fijo
    SinSenal: Rojo
```

| Color | Estado |
|-------|--------|
| Rojo | Sin señal WiFi |
| Azul parpadeando | Conectando |
| Azul fijo | Conectado a la red local |
| Verde | Conectado a la nube (pendiente) |

## Datos publicados

La misma lectura se entrega por dos vías.

| Vía | Dirección |
|-----|-----------|
| HTTP | `GET /api` (la página `/` es el dashboard) |
| MQTT | topic `monitor-ambiente/lecturas`, una vez por lectura |

```json
{
  "temperature": 27.2,
  "humidity": 52.0,
  "air": 366,
  "co2": 612,
  "dhtOk": true,
  "co2Level": "Buena",
  "temperatureLevel": "Regular",
  "humidityLevel": "Buena",
  "room": "Regular",
  "roomCause": "temperatura"
}
```

Si el DHT22 falla, `dhtOk` es `false` y `temperature` y `humidity` valen `0`. Quien consuma el dato debe revisar `dhtOk` antes de usarlos.

### Probar el broker

Abre dos terminales. En la primera, suscríbete al topic:

```powershell
docker exec -it monitor-aire-broker mosquitto_sub -t "monitor-ambiente/lecturas" -v
```

En la segunda, publica un mensaje de prueba:

```powershell
docker exec monitor-aire-broker mosquitto_pub -t "monitor-ambiente/lecturas" -m "hola"
```

Si el mensaje aparece en la primera terminal, el broker funciona. Con el ESP8266 conectado, cada 2 segundos llegará una lectura real.

## Estructura

| Archivo | Responsabilidad |
|---------|-----------------|
| `include/config.h` | Pines, calibración, rangos de calidad y tiempos |
| `include/secrets.example.h` | Plantilla de credenciales (la real, `secrets.h`, no se sube) |
| `src/Reading.h` | Estructura de una lectura y su calidad |
| `src/Sensors` | Lectura del DHT22 y MQ135, estimación de CO₂ y evaluación de la habitación |
| `src/ReadingJson` | Serializa una lectura a JSON, compartido por HTTP y MQTT |
| `src/Display` | Pantalla OLED |
| `src/StatusLed` | LED de estado |
| `src/WifiLink` | Conexión WiFi y reconexión |
| `src/WebDashboard` | Servidor web y mDNS |
| `src/MqttPublisher` | Publicación en el broker MQTT |
| `src/main.cpp` | Coordina los módulos |
| `data/index.html` | Página del dashboard |
| `broker/` | Mosquitto en Docker: puerto 1883 (MQTT) y 9001 (WebSocket) |
| `docs/wiring.svg` | Diagrama de conexiones |

## Limitaciones conocidas

- **Solo 2.4 GHz.** El ESP8266 no ve redes de 5 GHz. Algunos hotspots de celular cambian de banda solos.
- **CO₂ estimado.** El MQ135 reacciona a varios gases. El valor sale de la curva del datasheet y de una referencia (R0) que se aprende desde el arranque, asumiendo que el aire más limpio observado tiene 420 ppm. Sirve como tendencia, no como medición certificada.
- **Calibración del DHT22.** Los offsets de `config.h` se ajustaron contra un medidor de referencia. Revísalos para tu sensor.
- **`.local` en Android.** mDNS no funciona en todas las versiones. En ese caso, usa la IP.
- **MQTT sin autenticación.** El broker acepta conexiones anónimas y sin cifrado: es solo para una red local de desarrollo. No lo expongas a internet.
- **La IP del broker puede cambiar.** Si el equipo recibe otra IP, actualiza `MQTT_HOST` en `secrets.h`.

## Próximo paso

Mostrar las lecturas en un dashboard React, conectado al broker por WebSocket.

```mermaid
flowchart LR
    ESP[ESP8266] -- "MQTT :1883" --> B[(Mosquitto)]
    B -- "WebSocket :9001" --> UI[Dashboard<br/>React + Vite]
```