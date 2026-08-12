#pragma once
#include "command.hpp"
#include "validador.hpp"

// Valida el comando MKFS.
// Reglas: -id obligatorio (debe existir un montaje previo con ese id,
// generado por MOUNT), -type opcional (solo admite "Full", default Full).
void validarMkfs(const Command& c, ResultadoValidacion& r);
