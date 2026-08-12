#include "lexer.hpp"
#include <cctype>

Lexer::Lexer(const std::string& entrada) : entrada(entrada), posActual(0) {}

char Lexer::actual() const {
    if (finDeEntrada()) return '\0';
    return entrada[posActual];
}

void Lexer::avanzar() { posActual++; }

bool Lexer::finDeEntrada() const { return posActual >= entrada.size(); }

void Lexer::saltarEspacios() {
    while (!finDeEntrada() && std::isspace(static_cast<unsigned char>(actual()))) {
        avanzar();
    }
}

// El primer token de la línea siempre es el nombre del comando:
// letras/números hasta encontrar un espacio.
Token Lexer::leerPalabraComando() {
    int inicio = static_cast<int>(posActual);
    std::string lexema;
    while (!finDeEntrada() && !std::isspace(static_cast<unsigned char>(actual()))) {
        lexema += actual();
        avanzar();
    }
    return Token(TokenType::COMANDO, lexema, inicio);
}

// Lee un parámetro: empieza en '-' y termina antes del '='.
// Ej: en "-size=300" este método captura "-size"
Token Lexer::leerParametro() {
    int inicio = static_cast<int>(posActual);
    std::string lexema;
    lexema += actual();  // el '-'
    avanzar();
    while (!finDeEntrada() && actual() != '=' && !std::isspace(static_cast<unsigned char>(actual()))) {
        lexema += actual();
        avanzar();
    }
    return Token(TokenType::PARAMETRO, lexema, inicio);
}

// Lee el valor después del '='. Soporta dos formas:
//   1. Sin comillas: termina en espacio, o en un '-' que inicia el siguiente
//      parámetro (esto cubre casos como -fit=BF-path=... sin espacio de por medio).
//   2. Con comillas: "texto con espacios", termina en la comilla de cierre.
// Desde la posición actual (que debe apuntar a un '-'), mira hacia adelante
// SIN consumir caracteres para decidir si ese '-' realmente inicia un nuevo
// parámetro (ej: "...-path=...") o si es solo parte literal del valor
// (ej: una ruta como /home/mis-documentos o /home/no-existe.mia).
//
// Regla: si después del '-' hay únicamente letras/dígitos y luego aparece
// un '=' antes de un espacio o de otro '-', entonces SÍ es un nuevo parámetro.
bool Lexer::pareceInicioDeParametro() const {
    size_t j = posActual + 1; // saltar el '-' actual
    if (j >= entrada.size()) return false;

    while (j < entrada.size() && std::isalnum(static_cast<unsigned char>(entrada[j]))) {
        j++;
    }
    // Debe haber al menos una letra/dígito después del '-' (ej: "-path", no solo "-")
    if (j == posActual + 1) return false;

    return j < entrada.size() && entrada[j] == '=';
}

Token Lexer::leerValor() {
    int inicio = static_cast<int>(posActual);
    std::string lexema;

    if (actual() == '"') {
        avanzar(); // consumir comilla de apertura
        while (!finDeEntrada() && actual() != '"') {
            lexema += actual();
            avanzar();
        }
        if (finDeEntrada()) {
            errores.push_back({"Comilla sin cerrar en el valor", inicio});
        } else {
            avanzar(); // consumir comilla de cierre
        }
        return Token(TokenType::VALOR, lexema, inicio);
    }

    while (!finDeEntrada() && !std::isspace(static_cast<unsigned char>(actual()))) {
        if (actual() == '-' && pareceInicioDeParametro()) {
            break; // aquí sí empieza un nuevo parámetro, dejamos de leer el valor
        }
        lexema += actual();
        avanzar();
    }
    return Token(TokenType::VALOR, lexema, inicio);
}

std::vector<Token> Lexer::tokenizar() {
    std::vector<Token> tokens;
    saltarEspacios();

    // 1. Primer token: el comando (mkdisk, fdisk, mount, etc.)
    if (!finDeEntrada()) {
        tokens.push_back(leerPalabraComando());
    }

    // 2. El resto: pares -parametro=valor
    while (true) {
        saltarEspacios();
        if (finDeEntrada()) break;

        if (actual() == '-') {
            tokens.push_back(leerParametro());

            saltarEspacios();
            if (!finDeEntrada() && actual() == '=') {
                tokens.push_back(Token(TokenType::IGUAL, "=", static_cast<int>(posActual)));
                avanzar();
                tokens.push_back(leerValor());
            }
            // Si no hay '=', es un parámetro tipo "bandera" (ej: -r en mkfile).
            // No es un error léxico: el Parser/Validador decide si esa bandera
            // es válida para ese comando en particular.
        } else {
            // Carácter que no encaja en ninguna regla conocida -> error léxico
            int inicio = static_cast<int>(posActual);
            std::string desconocido(1, actual());
            avanzar();
            tokens.push_back(Token(TokenType::DESCONOCIDO, desconocido, inicio));
            errores.push_back({"Carácter/token inesperado: '" + desconocido + "'", inicio});
        }
    }

    tokens.push_back(Token(TokenType::FIN, "", static_cast<int>(entrada.size())));
    return tokens;
}

const std::vector<ErrorLexico>& Lexer::obtenerErrores() const {
    return errores;
}
