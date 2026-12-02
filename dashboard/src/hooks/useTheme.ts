import { useCallback, useEffect, useState } from 'react'

export type ThemePreference = 'light' | 'dark' | 'auto'

const STORAGE_KEY = 'monitor-ambiente:theme'

function readPreference(): ThemePreference {
  const saved = localStorage.getItem(STORAGE_KEY)
  return saved === 'light' || saved === 'dark' || saved === 'auto' ? saved : 'auto'
}

function systemTheme(): 'light' | 'dark' {
  return window.matchMedia('(prefers-color-scheme: dark)').matches ? 'dark' : 'light'
}

/**
 * Maneja el tema de la interfaz: claro, oscuro o automático (el del sistema).
 * La elección se guarda en el navegador y se aplica como atributo data-theme en <html>.
 */
export function useTheme() {
  const [preference, setPreference] = useState<ThemePreference>(readPreference)
  const [system, setSystem] = useState(systemTheme)

  // En modo automático, sigue los cambios del sistema operativo en vivo.
  useEffect(() => {
    const query = window.matchMedia('(prefers-color-scheme: dark)')
    const onChange = () => setSystem(query.matches ? 'dark' : 'light')
    query.addEventListener('change', onChange)
    return () => query.removeEventListener('change', onChange)
  }, [])

  const theme = preference === 'auto' ? system : preference

  useEffect(() => {
    document.documentElement.dataset.theme = theme
  }, [theme])

  const choose = useCallback((next: ThemePreference) => {
    localStorage.setItem(STORAGE_KEY, next)
    setPreference(next)
  }, [])

  return { preference, theme, choose }
}