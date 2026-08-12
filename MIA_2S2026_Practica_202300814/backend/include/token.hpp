#pragma once
#include <string>

// Tipos de token que puede reconocer nuestro analizador léxico.
// Un comando como: mkdisk -size=3000 -unit=K -path=/home/disco.mia
// se descompone en tokens de estos tipos.
enum class TokenType {
    COMANDO,        // ej: mkdisk, fdisk, mount ...
    PARAMETRO,       // ej: -size, -unit, -path ...
    IGUAL,           // el símbolo '='
    VALOR,           // ej: 3000, K, /home/disco.mia, "mis discos/disco.mia"
    DESCONOCIDO,     // cualquier cosa que no reconozcamos (genera error léxico)
    FIN              // marca el final de la línea de comando
};

struct Token {
    TokenType tipo;
    std::string lexema;   // el texto literal capturado, ej: "-size", "3000"
    int posicion;         // en qué columna del comando empieza (útil para reportar errores)

    Token(TokenType t, std::string l, int pos)
        : tipo(t), lexema(std::move(l)), posicion(pos) {}
};

// Convierte un TokenType a texto, útil para debug y para las respuestas JSON de error.
inline std::string tokenTypeToString(TokenType t) {
    switch (t) {
        case TokenType::COMANDO:     return "COMANDO";
        case TokenType::PARAMETRO:   return "PARAMETRO";
        case TokenType::IGUAL:       return "IGUAL";
        case TokenType::VALOR:       return "VALOR";
        case TokenType::DESCONOCIDO: return "DESCONOCIDO";
        case TokenType::FIN:         return "FIN";
    }
    return "?";
}
