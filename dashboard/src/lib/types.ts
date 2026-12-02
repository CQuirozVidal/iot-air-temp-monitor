/** Calidad de una variable, tal como la calcula el firmware. */
export type Quality = 'Buena' | 'Regular' | 'Mala' | '--'

/**
 * Lectura que publica el ESP8266 en el topic MQTT.
 * Los nombres coinciden con el JSON de src/ReadingJson.cpp del firmware.
 * Si dhtOk es false, temperature y humidity valen 0 y no deben usarse.
 */
export interface ReadingPayload {
  temperature: number
  humidity: number
  air: number
  co2: number
  dhtOk: boolean
  co2Level: Quality
  temperatureLevel: Quality
  humidityLevel: Quality
  room: Quality
  roomCause: string
}

/** Lectura ya recibida en el navegador, con su hora de llegada en milisegundos. */
export interface Reading extends ReadingPayload {
  at: number
}

/** Estado de la conexión con el broker. */
export type LinkStatus = 'connecting' | 'connected' | 'offline'