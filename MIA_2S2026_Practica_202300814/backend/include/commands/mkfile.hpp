#pragma once
#include "command.hpp"
#include "validador.hpp"

// Valida el comando MKFILE.
// Reglas: -path obligatorio, -r opcional (bandera sin valor), -size
// opcional (numérico, no negativo, default 0), -cont opcional (ruta,
// no puede estar vacío si se especifica).
void validarMkfile(const Command& c, ResultadoValidacion& r);
