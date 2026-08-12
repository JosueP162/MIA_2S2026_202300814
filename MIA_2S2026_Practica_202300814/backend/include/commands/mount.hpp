#pragma once
#include "command.hpp"
#include "validador.hpp"

// Valida el comando MOUNT.
// Reglas: -path obligatorio (el disco debe existir), -name obligatorio
// (la partición debe existir dentro de ese disco). Si es válido, genera
// un id y registra el montaje en el Estado para que MKFS lo pueda usar.
void validarMount(const Command& c, ResultadoValidacion& r);
