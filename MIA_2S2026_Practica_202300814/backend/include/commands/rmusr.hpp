#pragma once
#include "command.hpp"
#include "validador.hpp"

// Valida el comando RMUSR.
// Regla: -user obligatorio, y el usuario debe existir en el Estado
// (haber sido creado antes con MKUSR).
void validarRmusr(const Command& c, ResultadoValidacion& r);
