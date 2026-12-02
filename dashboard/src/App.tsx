import { useTheme, type ThemePreference } from './hooks/useTheme'
import { useReadings } from './hooks/useReadings'

const OPTIONS: { value: ThemePreference; label: string }[] = [
  { value: 'light', label: 'Claro' },
  { value: 'dark', label: 'Oscuro' },
  { value: 'auto', label: 'Auto' },
]

export default function App() {
  const { preference, theme, choose } = useTheme()
  const { status, readings, latest, error, url, topic } = useReadings()

  return (
    <div className="min-h-screen">
      <header className="flex flex-wrap items-center gap-3 bg-bar px-5 py-3 text-white">
        <h1 className="text-[15px] font-extrabold">Monitor de ambiente</h1>
        <div className="ml-auto flex">
          {OPTIONS.map((option) => (
            <button
              key={option.value}
              onClick={() => choose(option.value)}
              className={`-ml-px cursor-pointer border border-white/60 px-2.5 py-1 font-label text-xs font-bold uppercase tracking-wider ${
                preference === option.value ? 'border-[#ffd23f] bg-[#ffd23f] text-[#10131a]' : 'text-white'
              }`}
            >
              {option.label}
            </button>
          ))}
        </div>
      </header>

      <main className="space-y-4 p-5">
        <p className="font-label text-sm uppercase tracking-wider text-muted">
          Tema: {theme} · Conexión: {status} · Lecturas recibidas: {readings.length}
        </p>
        <p className="font-label text-xs text-muted">
          {url} → {topic}
        </p>
        {error && <p className="font-label text-sm text-bad">{error}</p>}
        <pre className="overflow-x-auto border border-line bg-panel p-4 text-sm">
          {latest ? JSON.stringify(latest, null, 2) : 'Esperando la primera lectura…'}
        </pre>
      </main>
    </div>
  )
}