#pragma once
#include "command.hpp"
#include "validador.hpp"

// Valida el comando MKUSR.
// Reglas: -user, -pass y -grp son todos obligatorios, cada uno con máximo
// 10 caracteres. El usuario no debe existir ya en el Estado.
void validarMkusr(const Command& c, ResultadoValidacion& r);
