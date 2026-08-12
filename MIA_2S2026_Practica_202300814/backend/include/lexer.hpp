#pragma once
#include <string>
#include <vector>
#include "token.hpp"

// Representa un error léxico encontrado durante el análisis.
struct ErrorLexico {
    std::string mensaje;
    int posicion;
};

class Lexer {
public:
    explicit Lexer(const std::string& entrada);

    // Analiza toda la línea y devuelve la lista de tokens encontrados.
    // Si hay caracteres inválidos, se agregan tokens DESCONOCIDO y se
    // registran en 'errores' (se puede consultar con obtenerErrores()).
    std::vector<Token> tokenizar();

    const std::vector<ErrorLexico>& obtenerErrores() const;

private:
    std::string entrada;
    size_t posActual;
    std::vector<ErrorLexico> errores;

    char actual() const;
    void avanzar();
    bool finDeEntrada() const;
    void saltarEspacios();

    Token leerPalabraComando();
    Token leerParametro();
    Token leerValor();
    bool pareceInicioDeParametro() const;
};
