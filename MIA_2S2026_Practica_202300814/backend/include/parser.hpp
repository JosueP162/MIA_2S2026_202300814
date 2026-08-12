#pragma once
#include <vector>
#include <string>
#include "token.hpp"
#include "command.hpp"

struct ErrorSintactico {
    std::string mensaje;
    int posicion;
};

class Parser {
public:
    // Recibe los tokens ya generados por el Lexer y arma un Command.
    // Aquí se valida la ESTRUCTURA general (orden: comando, luego pares
    // parametro=valor), NO el significado de cada parámetro (eso lo hace
    // el Validador específico de cada comando).
    Command parsear(const std::vector<Token>& tokens);

    const std::vector<ErrorSintactico>& obtenerErrores() const;

private:
    std::vector<ErrorSintactico> errores;
};
