#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <optional>
#include "command.hpp"

// Estas funciones son usadas por TODOS los archivos de commands/*.cpp
// para no repetir la misma lógica 8 veces.

inline std::string aMayus(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::toupper(c); });
    return s;
}

inline bool tieneParam(const Command& c, const std::string& clave) {
    return c.parametros.find(clave) != c.parametros.end();
}

inline std::string obtener(const Command& c, const std::string& clave, const std::string& porDefecto = "") {
    auto it = c.parametros.find(clave);
    return it != c.parametros.end() ? it->second : porDefecto;
}

// Intenta convertir a número; si no se puede, devuelve nullopt (error de tipo)
inline std::optional<long> aNumero(const std::string& s) {
    if (s.empty()) return std::nullopt;
    try {
        size_t pos;
        long v = std::stol(s, &pos);
        if (pos != s.size()) return std::nullopt; // había caracteres no numéricos
        return v;
    } catch (...) {
        return std::nullopt;
    }
}

inline bool valorPermitido(const std::string& valor, const std::vector<std::string>& permitidos) {
    std::string v = aMayus(valor);
    return std::find(permitidos.begin(), permitidos.end(), v) != permitidos.end();
}
