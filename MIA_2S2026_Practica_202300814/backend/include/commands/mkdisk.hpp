#pragma once
#include "command.hpp"
#include "validador.hpp"

// Valida el comando MKDISK.
// Reglas (ver enunciado): -size obligatorio y > 0, -fit opcional (BF/FF/WF,
// default FF), -unit opcional (K/M, default M), -path obligatorio.
// Si todo es válido, registra el disco en el Estado en memoria.
void validarMkdisk(const Command& c, ResultadoValidacion& r);
