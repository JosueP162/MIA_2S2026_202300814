# Manual Técnico
## Analizador Léxico y Sintáctico de Comandos EXT2 (Práctica 1)

**Universidad San Carlos de Guatemala**
Facultad de Ingeniería — Ingeniería en Ciencias y Sistemas
Manejo e Implementación de Archivos — Segundo Semestre 2026

Repositorio: `MIA_2S2026_Practica_carnet`

---

## 1. Introducción

Este documento describe cómo está construido el analizador de comandos EXT2 que se pidió en la Práctica 1. La idea del proyecto es sencilla en el papel: recibir comandos de texto como los que usa un administrador de sistemas de archivos (`mkdisk`, `fdisk`, `mount`, etc.) y revisar que estén bien escritos, sin llegar a ejecutar nada real sobre discos o particiones.

Vale la pena aclarar algo desde el inicio porque cambió el enfoque del desarrollo a mitad de camino: en el foro de la práctica, el auxiliar Jonatan Rojas confirmó que para esta entrega solo se evalúa el reconocimiento léxico y sintáctico de los comandos, y que la parte funcional (crear discos de verdad, llevar el control de qué partición pertenece a qué disco, etc.) se va a trabajar más adelante en el Proyecto No. 1. Por eso el sistema que se presenta aquí no guarda ningún tipo de estado entre un comando y otro; cada línea se analiza de forma independiente.

---

## 2. Cómo está armado el sistema

El proyecto se divide en dos partes que corren por separado y se comunican por HTTP: un backend en C++ que hace todo el trabajo de análisis, y un frontend en React que sirve únicamente como interfaz para escribir comandos y ver los resultados. Se decidió esta separación porque así lo pedía el enunciado (backend obligatorio en C++, frontend con algún framework moderno), pero también porque resulta más cómodo probar el analizador directamente con curl o Postman sin necesidad de tener el frontend corriendo.

Cuando el usuario escribe uno o varios comandos y presiona "Analizar", el frontend junta todo el texto del cuadro y lo manda en una sola petición POST a `/api/analyze`. El backend separa ese texto en líneas (ignorando las que empiezan con `#` o están vacías) y procesa cada línea por separado, devolviendo un arreglo con el resultado de cada una.

### 2.1 Las tres etapas del análisis

Dentro del backend, cada línea pasa por tres pasos consecutivos antes de llegar a una respuesta final:

```
texto de la línea
     │
     ▼
  Lexer   → separa la línea en tokens (COMANDO, PARAMETRO, IGUAL, VALOR)
     │
     ▼
  Parser  → agrupa los tokens en un objeto Command (nombre + parámetros)
     │
     ▼
 Validador → aplica las reglas específicas de ese comando
```

Si el lexer encuentra un carácter que no puede clasificar, ya no tiene sentido seguir con el parser — se corta ahí y se reporta el error léxico. Lo mismo pasa entre el parser y el validador: si la estructura general de la línea está mal (por ejemplo, un parámetro sin su `=` correspondiente), no se llega a revisar el significado de cada valor.

### 2.2 El lexer

Está en `lexer.cpp`. Recorre la línea carácter por carácter con un puntero de posición (`posActual`) y va reconociendo patrones: el primer bloque de texto sin espacios es el nombre del comando, luego cada `-algo` es un parámetro, el `=` se captura aparte, y lo que sigue después es el valor.

La parte más delicada de escribir el lexer fue decidir cómo leer un valor sin comillas. Al inicio simplemente cortaba el valor apenas encontraba un guion, pensando que ahí siempre empezaba el siguiente parámetro — pero eso rompía rutas normales como `/home/mis-documentos` o `/home/no-existe.mia`, porque el guion ahí es parte de la ruta, no el inicio de un parámetro. Se solucionó agregando una función de "mirar hacia adelante" (`pareceInicioDeParametro`) que revisa si después del guion viene una palabra seguida de un `=` antes de cualquier espacio; solo en ese caso se considera que ahí empieza un parámetro nuevo. Si no, el guion se toma como parte literal del valor.

También hubo que darle un tratamiento especial al parámetro `-r` de MKFILE, que en los ejemplos del enunciado aparece sin valor (`mkfile -path=... -r`). El lexer no lo trata como error: si después de un parámetro no viene un `=`, simplemente se registra como un parámetro tipo bandera y se le asigna internamente el valor `"true"`.

### 2.3 El parser

En `parser.cpp`. Recibe la lista de tokens ya generada y arma un objeto `Command` con el nombre del comando y un mapa de sus parámetros. Aquí se normalizan los nombres de parámetro a minúsculas, porque el enunciado muestra ejemplos mezclando mayúsculas y minúsculas indistintamente (`-Size`, `-SIZE`, `-size` deberían tratarse igual). También es responsabilidad del parser detectar si un mismo parámetro aparece dos veces en la misma línea, cosa que no tendría sentido permitir.

### 2.4 El validador

Es la etapa donde realmente se aplican las reglas propias de cada comando. Se decidió no meter toda esta lógica en un solo archivo gigante — en un primer intento sí se hizo así y terminó siendo difícil de navegar — así que se separó en un archivo `.cpp` por comando dentro de `src/commands/`, y `validador.cpp` quedó reducido a un simple "switch" que, según el nombre del comando, llama a la función correspondiente. Esto hace mucho más fácil ubicar y modificar la lógica de un comando específico sin tener que buscar entre las de los otros siete.

---

## 3. La API REST

El backend expone dos rutas. `GET /api/health` sirve solo para que el frontend confirme al cargar que el servidor está disponible. La ruta importante es `POST /api/analyze`.

### 3.1 Petición

```json
{
  "comando": "mkdisk -size=3000 -unit=K -path=/home/user/Disco1.mia"
}
```

El campo `comando` puede traer varias líneas separadas por saltos de línea (`\n`); así se puede analizar un script completo de una sola vez, en vez de mandar un comando por petición.

### 3.2 Respuesta

```json
{
  "resultados": [
    {
      "linea": 1,
      "texto": "mkdisk -size=3000 -unit=K -path=/home/user/Disco1.mia",
      "comando": "mkdisk",
      "valido": true,
      "tokens": [ ... ],
      "erroresLexicos": [],
      "erroresSintacticos": [],
      "erroresSemanticos": []
    }
  ]
}
```

Se separaron los errores en tres listas distintas (léxicos, sintácticos, semánticos) en vez de una sola lista genérica, porque así el frontend puede, si se quiere, mostrarlos de forma diferenciada o darles distinto color según el tipo de problema — aunque en la versión actual del frontend se muestran todos juntos por simplicidad.

---

## 4. Reglas de validación por comando

A continuación se detallan las reglas implementadas para cada uno de los ocho comandos. Todas corresponden directamente a lo que pide el enunciado de la práctica; ninguna involucra verificar si algo "ya existe" o "no existe", por la razón explicada en la introducción.

### 4.1 MKDISK — `backend/src/commands/mkdisk.cpp`

| Parámetro | Obligatorio | Regla |
|---|---|---|
| `-size` | Sí | Numérico y mayor que 0 |
| `-fit` | No | BF, FF o WF (si no viene, se asume FF) |
| `-unit` | No | K o M (si no viene, se asume M) |
| `-path` | Sí | Solo se valida que esté presente |

### 4.2 RMDISK — `backend/src/commands/rmdisk.cpp`

| Parámetro | Obligatorio | Regla |
|---|---|---|
| `-path` | Sí | Solo se valida que esté presente |

### 4.3 FDISK — `backend/src/commands/fdisk.cpp`

| Parámetro | Obligatorio | Regla |
|---|---|---|
| `-size` | Sí | Numérico y mayor que 0 |
| `-unit` | No | B, K o M (default K) |
| `-path` | Sí | Solo se valida que esté presente |
| `-type` | No | P, E o L (default P) |
| `-fit` | No | BF, FF o WF |
| `-name` | Sí | Solo se valida que esté presente |

### 4.4 MOUNT — `backend/src/commands/mount.cpp`

| Parámetro | Obligatorio | Regla |
|---|---|---|
| `-path` | Sí | Solo se valida que esté presente |
| `-name` | Sí | Solo se valida que esté presente |

### 4.5 MKFS — `backend/src/commands/mkfs.cpp`

| Parámetro | Obligatorio | Regla |
|---|---|---|
| `-id` | Sí | Solo se valida que esté presente |
| `-type` | No | Únicamente se acepta el valor Full |

### 4.6 MKUSR — `backend/src/commands/mkusr.cpp`

| Parámetro | Obligatorio | Regla |
|---|---|---|
| `-user` | Sí | Máximo 10 caracteres |
| `-pass` | Sí | Máximo 10 caracteres |
| `-grp` | Sí | Máximo 10 caracteres |

### 4.7 RMUSR — `backend/src/commands/rmusr.cpp`

| Parámetro | Obligatorio | Regla |
|---|---|---|
| `-user` | Sí | Solo se valida que esté presente |

### 4.8 MKFILE — `backend/src/commands/mkfile.cpp`

| Parámetro | Obligatorio | Regla |
|---|---|---|
| `-path` | Sí | Admite comillas para rutas con espacios |
| `-r` | No | Bandera sin valor, no se valida contenido |
| `-size` | No | Numérico, no puede ser negativo (default 0) |
| `-cont` | No | Si se especifica, no puede venir vacío |

---

## 5. Decisiones de diseño y cosas pendientes

Usar `httplib` para el servidor fue una decisión práctica: es una sola cabecera, no requiere instalar ni compilar nada aparte, y es suficiente para un servicio pequeño como este. Para el manejo del JSON del body sí se optó por integrar `nlohmann/json` en vez de seguir parseando el texto a mano con `find()` y `substr()` — la primera versión hecha a mano tenía un bug con rutas que llevaban comillas escapadas dentro del JSON, y no valía la pena mantener ese código cuando ya existe una librería estándar y confiable para esto.

Quedan algunas cosas fuera del alcance actual, casi todas relacionadas con la aclaración del auxiliar sobre no simular estado real:

- El archivo `estado.hpp` se dejó escrito en el repositorio pero no se está compilando ni usando en ningún comando. Sirve como punto de partida para cuando en el Proyecto No. 1 sí haya que llevar control de discos, particiones y usuarios existentes.
- El lector de valores sin comillas todavía puede confundirse en casos muy particulares donde un guion va seguido inmediatamente de letras y un `=` sin que eso sea la intención (por ejemplo un nombre de archivo raro tipo `dato-x=1.txt` sin comillas). En la práctica, para los comandos y rutas que pide el enunciado, no se presentó ningún caso así.
- Los caracteres no reconocidos por el lexer se reportan uno por uno en vez de agruparse; por ejemplo, un símbolo inválido seguido de texto genera varios mensajes de error en lugar de uno solo. Funciona correctamente para efectos de detección, pero se podría mejorar la presentación agrupando caracteres desconocidos consecutivos en un solo mensaje.