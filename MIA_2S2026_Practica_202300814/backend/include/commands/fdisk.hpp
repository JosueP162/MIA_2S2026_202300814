#pragma once
#include "command.hpp"
#include "validador.hpp"

// Valida el comando FDISK.
// Reglas: -size obligatorio y > 0, -unit opcional (B/K/M, default K),
// -path obligatorio (el disco debe existir), -type opcional (P/E/L,
// default P, solo una extendida por disco), -fit opcional (BF/FF/WF),
// -name obligatorio y único dentro del disco.
void validarFdisk(const Command& c, ResultadoValidacion& r);
