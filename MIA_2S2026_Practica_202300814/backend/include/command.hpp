#pragma once
#include <string>
#include <map>
#include <vector>

// Representa un comando ya organizado por el parser:
// nombre = "mkdisk", parametros = { "-size": "3000", "-unit": "K", ... }
struct Command {
    std::string nombre;                          // en minúsculas, ej: "mkdisk"
    std::map<std::string, std::string> parametros; // clave SIN guion, ej: "size" -> "3000"
    std::vector<std::string> ordenParametros;      // para detectar parámetros duplicados
    int lineaOriginal = 0;
    std::string textoOriginal;
};
