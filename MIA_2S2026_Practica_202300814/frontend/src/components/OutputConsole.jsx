export default function OutputConsole({ resultados }) {
  if (!resultados || resultados.length === 0) {
    return (
      <div className="panel">
        <h2>Resultado</h2>
        <p style={{ opacity: 0.6, fontSize: 13 }}>Aún no has analizado ningún comando.</p>
      </div>
    )
  }

  return (
    <div className="panel">
      <h2>Resultado</h2>
      {resultados.map((r) => (
        <div key={r.linea} className={`linea-resultado ${r.valido ? 'valido' : 'invalido'}`}>
          <div className="linea-texto">
            <span className={`linea-badge ${r.valido ? 'badge-ok' : 'badge-error'}`}>
              {r.valido ? 'OK' : 'ERROR'}
            </span>
            L{r.linea}: {r.texto}
          </div>

          {r.erroresLexicos?.map((e, i) => (
            <div key={`lex-${i}`} className="error-item">léxico: {e.mensaje} (pos {e.posicion})</div>
          ))}
          {r.erroresSintacticos?.map((e, i) => (
            <div key={`sin-${i}`} className="error-item">sintáctico: {e.mensaje} (pos {e.posicion})</div>
          ))}
          {r.erroresSemanticos?.map((e, i) =>
            e.startsWith('[info]') ? (
              <div key={`sem-${i}`} className="info-item">{e.replace('[info] ', '')}</div>
            ) : (
              <div key={`sem-${i}`} className="error-item">{e}</div>
            )
          )}
        </div>
      ))}
    </div>
  )
}
