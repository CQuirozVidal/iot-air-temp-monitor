# IoT Air & Temp Monitor

![ESP8266](https://img.shields.io/badge/ESP8266-NodeMCU-E7352C?logo=espressif&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-Arduino-F5822A?logo=platformio&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)

Monitor de temperatura, humedad y calidad del aire con un NodeMCU ESP8266. Muestra las lecturas en una pantalla OLED, indica el estado de conexión con un LED RGB y sirve un dashboard web en la red local.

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
    end

    subgraph Salidas
        OLED[OLED 128x32]
        LED[LED RGB]
        PHONE[Navegador<br/>celular o PC]
    end

    DHT --> S
    MQ --> S
    S --> M
    M --> OLED
    W -- estado --> M
    M --> LED
    M --> WEB
    WEB -- "HTTP / y /api" --> PHONE
```

## Inicio rápido

1. Copia las credenciales de ejemplo y complétalas con una red WiFi de **2.4 GHz**:

   ```powershell
   Copy-Item include/secrets.example.h include/secrets.h
   ```

2. Sube la página web a la memoria flash (LittleFS):

   ```powershell
   pio run --target uploadfs
   ```

3. Sube el firmware:

   ```powershell
   pio run --target upload
   ```

4. Abre el dashboard desde un dispositivo en la misma red: `http://monitor-aire.local`, o la IP que muestra la OLED al conectarse.

> Cierra el monitor serie antes de subir: ocupa el puerto COM.

## Hardware

| Componente | Pin NodeMCU | Notas |
|------------|-------------|-------|
| DHT22 (DATA) | D5 | Pull-up de 10k entre DATA y 3V3. Alimentado a 3V3. |
| MQ135 (AO) | A0 | Divisor 10k / 20k para bajar 5 V a 3.3 V. Alimentado a Vin (5 V). |
| OLED SSD1306 128x32 | SDA = D2, SCL = D1 | I2C, dirección `0x3C`. Alimentada a 3V3. |
| LED RGB KY-016 | R = D0, G = D6, B = D7 | Cátodo común. |

![Diagrama de conexiones](docs/wiring.svg)

D3 y D4 no se usan para el DHT22: son pines de arranque con pull-up integrada y deforman la señal.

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

## Endpoints

| Ruta | Respuesta |
|------|-----------|
| `/` | Dashboard (`data/index.html`) |
| `/api` | Última lectura en JSON |

```json
{"temperature":28.7,"humidity":43.8,"air":366,"co2":420,"level":"Buena","dhtOk":true}
```

## Estructura

| Archivo | Responsabilidad |
|---------|-----------------|
| `include/config.h` | Pines, calibración y tiempos |
| `src/Sensors` | Lectura del DHT22 y MQ135, estimación de CO₂ |
| `src/Display` | Pantalla OLED |
| `src/StatusLed` | LED de estado |
| `src/WifiLink` | Conexión WiFi y reconexión |
| `src/WebDashboard` | Servidor web y mDNS |
| `src/main.cpp` | Coordina los módulos |
| `data/index.html` | Página del dashboard |

## Limitaciones conocidas

- **Solo 2.4 GHz.** El ESP8266 no ve redes de 5 GHz. Algunos hotspots de celular cambian de banda solos.
- **CO₂ estimado.** El MQ135 reacciona a varios gases. El valor sale de la curva del datasheet y una referencia (R0) que se aprende desde el arranque, asumiendo que el aire más limpio observado tiene 420 ppm. Sirve como tendencia, no como medición certificada.
- **Calibración del DHT22.** Los offsets de `config.h` se ajustaron contra un medidor de referencia. Revísalos para tu sensor.
- **`.local` en Android.** mDNS no funciona en todas las versiones. En ese caso, usa la IP.

## Próximo paso

Publicar las lecturas por MQTT y mostrarlas en un dashboard React.

```mermaid
flowchart LR
    ESP[ESP8266] -- "MQTT :1883" --> B[(Mosquitto)]
    B -- "WebSocket :9001" --> UI[Dashboard<br/>React + Vite]
```
