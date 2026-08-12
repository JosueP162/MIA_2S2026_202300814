import { useState, useEffect } from 'react'
import CommandInput from './components/CommandInput.jsx'
import OutputConsole from './components/OutputConsole.jsx'

const API_URL = 'http://localhost:8080'

export default function App() {
  const [comando, setComando] = useState('')
  const [resultados, setResultados] = useState([])
  const [cargando, setCargando] = useState(false)
  const [conectado, setConectado] = useState(null) // null = sin verificar aún

  useEffect(() => {
    fetch(`${API_URL}/api/health`)
      .then((res) => res.ok ? setConectado(true) : setConectado(false))
      .catch(() => setConectado(false))
  }, [])

  async function analizar() {
    setCargando(true)
    try {
      const res = await fetch(`${API_URL}/api/analyze`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ comando }),
      })
      const data = await res.json()
      setResultados(data.resultados || [])
    } catch (err) {
      alert('No se pudo conectar con el backend. ¿Está corriendo en el puerto 8080?')
    } finally {
      setCargando(false)
    }
  }

  return (
    <div className="app">
      <h1>Analizador Léxico y Sintáctico de Comandos EXT2</h1>

      <div className="estado-conexion">
        {conectado === null && 'Verificando conexión con el backend...'}
        {conectado === true && <span className="estado-ok">● Backend conectado (localhost:8080)</span>}
        {conectado === false && <span className="estado-error">● No se pudo conectar al backend. Corre el servidor de C++ primero.</span>}
      </div>

      <CommandInput valor={comando} onChange={setComando} onAnalizar={analizar} cargando={cargando} />
      <OutputConsole resultados={resultados} />
    </div>
  )
}
