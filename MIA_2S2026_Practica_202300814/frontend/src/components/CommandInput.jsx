export default function CommandInput({ valor, onChange, onAnalizar, cargando }) {
  return (
    <div className="panel">
      <h2>Entrada de comandos</h2>
      <p style={{ fontSize: 13, opacity: 0.8 }}>
        Escribe uno o varios comandos (uno por línea). Las líneas que empiezan con # se ignoran.
      </p>
      <textarea
        value={valor}
        onChange={(e) => onChange(e.target.value)}
        placeholder={'mkdisk -size=3000 -unit=K -path=/home/user/Disco1.mia\nfdisk -size=300 -path=/home/user/Disco1.mia -name=Particion1'}
      />
      <div>
        <button onClick={onAnalizar} disabled={cargando}>
          {cargando ? 'Analizando...' : 'Analizar'}
        </button>
      </div>
    </div>
  )
}
