#include "parser.hpp"
#include <algorithm>
#include <cctype>

// Convierte "-Size" o "-SIZE" a "size" (los parámetros no distinguen mayúsculas
// según los ejemplos del enunciado: "-Size=3000" y "-size=3000" son equivalentes)
static std::string normalizar(const std::string& s) {
    std::string r = s;
    if (!r.empty() && r[0] == '-') r = r.substr(1);
    std::transform(r.begin(), r.end(), r.begin(), [](unsigned char c) { return std::tolower(c); });
    return r;
}

Command Parser::parsear(const std::vector<Token>& tokens) {
    Command cmd;
    errores.clear();

    size_t i = 0;
    if (i < tokens.size() && tokens[i].tipo == TokenType::COMANDO) {
        std::string nombreMin = tokens[i].lexema;
        std::transform(nombreMin.begin(), nombreMin.end(), nombreMin.begin(),
                        [](unsigned char c) { return std::tolower(c); });
        cmd.nombre = nombreMin;
        i++;
    } else {
        errores.push_back({"Se esperaba el nombre de un comando al inicio de la línea", 0});
        return cmd;
    }

    // Ahora esperamos: PARAMETRO IGUAL VALOR, repetido, hasta FIN.
    while (i < tokens.size() && tokens[i].tipo != TokenType::FIN) {
        if (tokens[i].tipo == TokenType::DESCONOCIDO) {
            // Ya reportado por el lexer, el parser solo lo salta para seguir revisando el resto.
            i++;
            continue;
        }

        if (tokens[i].tipo != TokenType::PARAMETRO) {
            errores.push_back({"Se esperaba un parámetro (ej: -size) pero se encontró '" +
                                tokens[i].lexema + "'", tokens[i].posicion});
            i++;
            continue;
        }

        std::string clave = normalizar(tokens[i].lexema);
        int posParam = tokens[i].posicion;
        i++;

        std::string valor;
        if (i < tokens.size() && tokens[i].tipo == TokenType::IGUAL) {
            i++; // consumir '='
            if (i >= tokens.size() || tokens[i].tipo != TokenType::VALOR) {
                errores.push_back({"Falta un valor después de '-" + clave + "='", posParam});
                continue;
            }
            valor = tokens[i].lexema;
            i++;
        } else {
            // Parámetro tipo "bandera", sin valor (ej: -r en mkfile)
            valor = "true";
        }

        // Detectar parámetros duplicados, ej: -path=... -path=... en el mismo comando
        if (cmd.parametros.find(clave) != cmd.parametros.end()) {
            errores.push_back({"El parámetro '-" + clave + "' está repetido", posParam});
        }

        cmd.parametros[clave] = valor;
        cmd.ordenParametros.push_back(clave);
    }

    return cmd;
}

const std::vector<ErrorSintactico>& Parser::obtenerErrores() const {
    return errores;
}
