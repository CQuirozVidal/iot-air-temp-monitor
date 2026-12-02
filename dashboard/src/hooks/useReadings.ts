import { useEffect, useState } from 'react'
import mqtt from 'mqtt'
import type { LinkStatus, Reading, ReadingPayload } from '../lib/types'

/** Lecturas que se conservan en memoria. A una cada 2 s son unos 30 minutos. */
const MAX_READINGS = 900

const DEFAULT_URL = `ws://${window.location.hostname}:9001`
const DEFAULT_TOPIC = 'monitor-ambiente/lecturas'

/**
 * Se conecta al broker MQTT por WebSocket y acumula las lecturas que publica el dispositivo.
 *
 * La dirección por defecto usa el mismo equipo que sirve la página, así funciona
 * también al abrirla desde el celular (donde "localhost" sería el propio celular).
 */
export function useReadings() {
  const url = import.meta.env.VITE_MQTT_URL ?? DEFAULT_URL
  const topic = import.meta.env.VITE_MQTT_TOPIC ?? DEFAULT_TOPIC

  const [status, setStatus] = useState<LinkStatus>('connecting')
  const [readings, setReadings] = useState<Reading[]>([])
  const [error, setError] = useState<string | null>(null)

  useEffect(() => {
    const client = mqtt.connect(url, { reconnectPeriod: 3000, connectTimeout: 5000 })

    client.on('connect', () => {
      setStatus('connected')
      setError(null)
      client.subscribe(topic)
    })
    client.on('reconnect', () => setStatus('connecting'))
    client.on('offline', () => setStatus('offline'))
    client.on('error', (err) => {
      setStatus('offline')
      setError(err.message)
    })
        client.on('message', (_topic, message) => {
      try {
        const payload = JSON.parse(message.toString()) as ReadingPayload
        setError(null)
        setReadings((previous) => [...previous, { ...payload, at: Date.now() }].slice(-MAX_READINGS))
      } catch {
        setError('Llegó un mensaje con formato inválido.')
      }
    })

    // Al desmontar el componente, cierra la conexión para no dejar clientes colgados en el broker.
    return () => {
      client.end(true)
    }
  }, [url, topic])

  return { status, readings, latest: readings.at(-1) ?? null, error, url, topic }
}