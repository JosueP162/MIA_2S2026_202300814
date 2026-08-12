#include "validador.hpp"
#include "commands/mkdisk.hpp"
#include "commands/rmdisk.hpp"
#include "commands/fdisk.hpp"
#include "commands/mount.hpp"
#include "commands/mkfs.hpp"
#include "commands/mkusr.hpp"
#include "commands/rmusr.hpp"
#include "commands/mkfile.hpp"
#include <algorithm>
#include <vector>

// Este archivo YA NO contiene la lógica de cada comando (esa vive en
// src/commands/*.cpp, un archivo por comando). Aquí solo se decide,
// según el nombre del comando, a cuál función de validación llamar.

ResultadoValidacion validarComando(const Command& cmd) {
    ResultadoValidacion r;

    static const std::vector<std::string> comandosValidos = {
        "mkdisk", "rmdisk", "fdisk", "mount", "mkfs", "mkusr", "rmusr", "mkfile"
    };

    if (std::find(comandosValidos.begin(), comandosValidos.end(), cmd.nombre) == comandosValidos.end()) {
        r.errores.push_back("Comando no reconocido: '" + cmd.nombre + "'");
        r.valido = false;
        return r;
    }

    if (cmd.nombre == "mkdisk") validarMkdisk(cmd, r);
    else if (cmd.nombre == "rmdisk") validarRmdisk(cmd, r);
    else if (cmd.nombre == "fdisk") validarFdisk(cmd, r);
    else if (cmd.nombre == "mount") validarMount(cmd, r);
    else if (cmd.nombre == "mkfs") validarMkfs(cmd, r);
    else if (cmd.nombre == "mkusr") validarMkusr(cmd, r);
    else if (cmd.nombre == "rmusr") validarRmusr(cmd, r);
    else if (cmd.nombre == "mkfile") validarMkfile(cmd, r);

    // Un mensaje que empieza con "[info]" no cuenta como error real (ej: id generado en MOUNT)
    for (auto& e : r.errores) {
        if (e.rfind("[info]", 0) != 0) { r.valido = false; break; }
    }

    return r;
}
