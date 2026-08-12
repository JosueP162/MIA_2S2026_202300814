#pragma once
#include "command.hpp"
#include "validador.hpp"

// Valida el comando RMDISK.
// Regla: -path obligatorio, y el disco debe existir en el Estado (haber
// sido creado antes con MKDISK). Si es válido, elimina el disco del Estado.
void validarRmdisk(const Command& c, ResultadoValidacion& r);
