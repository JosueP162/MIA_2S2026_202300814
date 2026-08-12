#include "httplib.h"
#include "nlohmann/json.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "validador.hpp"
#include <iostream>
#include <sstream>

using json = nlohmann::json;

// Quita espacios al inicio/fin de una línea
static std::string recortar(const std::string& s) {
    size_t inicio = s.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) return "";
    size_t fin = s.find_last_not_of(" \t\r\n");
    return s.substr(inicio, fin - inicio + 1);
}

// Procesa UNA línea de comando: lexer -> parser -> validador
// Devuelve un objeto JSON con el detalle completo (para poder mostrarlo
// en el frontend: tokens, errores léxicos, errores sintácticos y semánticos).
json procesarLinea(const std::string& linea, int numeroLinea) {
    json resultado;
    resultado["linea"] = numeroLinea;
    resultado["texto"] = linea;

    Lexer lexer(linea);
    auto tokens = lexer.tokenizar();
    auto erroresLexicos = lexer.obtenerErrores();

    json tokensJson = json::array();
    for (auto& t : tokens) {
        tokensJson.push_back({
            {"tipo", tokenTypeToString(t.tipo)},
            {"lexema", t.lexema},
            {"posicion", t.posicion}
        });
    }
    resultado["tokens"] = tokensJson;

    json erroresLexJson = json::array();
    for (auto& e : erroresLexicos) {
        erroresLexJson.push_back({{"mensaje", e.mensaje}, {"posicion", e.posicion}});
    }
    resultado["erroresLexicos"] = erroresLexJson;

    if (!erroresLexicos.empty()) {
        resultado["valido"] = false;
        resultado["erroresSintacticos"] = json::array();
        resultado["erroresSemanticos"] = json::array();
        return resultado;
    }

    Parser parser;
    Command cmd = parser.parsear(tokens);
    auto erroresSintacticos = parser.obtenerErrores();

    json erroresSinJson = json::array();
    for (auto& e : erroresSintacticos) {
        erroresSinJson.push_back({{"mensaje", e.mensaje}, {"posicion", e.posicion}});
    }
    resultado["erroresSintacticos"] = erroresSinJson;

    if (!erroresSintacticos.empty()) {
        resultado["valido"] = false;
        resultado["erroresSemanticos"] = json::array();
        return resultado;
    }

    ResultadoValidacion val = validarComando(cmd);
    json erroresSemJson = json::array();
    for (auto& e : val.errores) erroresSemJson.push_back(e);
    resultado["erroresSemanticos"] = erroresSemJson;
    resultado["valido"] = val.valido;
    resultado["comando"] = cmd.nombre;

    return resultado;
}

int main() {
    httplib::Server servidor;

    servidor.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Headers", "Content-Type"},
        {"Access-Control-Allow-Methods", "POST, GET, OPTIONS"}
    });

    servidor.Options(".*", [](const httplib::Request&, httplib::Response& res) {
        res.status = 200;
    });

    servidor.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(R"({"status": "ok"})", "application/json");
    });

    servidor.Post("/api/analyze", [](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);
            std::string script = body.value("comando", "");

            json resultados = json::array();
            std::istringstream stream(script);
            std::string linea;
            int numero = 1;

            while (std::getline(stream, linea)) {
                std::string limpia = recortar(linea);
                // Se ignoran líneas vacías y comentarios que empiezan con '#'
                if (!limpia.empty() && limpia[0] != '#') {
                    resultados.push_back(procesarLinea(limpia, numero));
                }
                numero++;
            }

            json respuesta;
            respuesta["resultados"] = resultados;
            res.set_content(respuesta.dump(), "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            json err;
            err["error"] = std::string("JSON inválido: ") + e.what();
            res.set_content(err.dump(), "application/json");
        }
    });

    std::cout << "Servidor escuchando en http://localhost:8080" << std::endl;
    servidor.listen("0.0.0.0", 8080);

    return 0;
}
