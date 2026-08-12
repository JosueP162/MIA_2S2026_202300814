#pragma once
#include <string>
#include <vector>
#include "command.hpp"

struct ResultadoValidacion {
    bool valido = true;
    std::vector<std::string> errores;
};

// Recibe el Command ya parseado y aplica las reglas semánticas específicas
// de cada comando (obligatoriedad de parámetros, rangos, valores permitidos).
// También actualiza el Estado en memoria cuando corresponde (ej: registrar
// que un disco fue "creado" para que comandos futuros como FDISK lo encuentren).
ResultadoValidacion validarComando(const Command& cmd);
