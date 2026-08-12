#include "commands/fdisk.hpp"
#include "validador_utils.hpp"

// Solo validacion lexica/sintactica de FDISK.
// (Verificar que el disco exista, o que el nombre de particion no se repita,
// requiere estado real entre comandos -> eso es funcionalidad del Proyecto No.1)

void validarFdisk(const Command& c, ResultadoValidacion& r) {
    if (!tieneParam(c, "size")) {
        r.errores.push_back("Falta el parametro obligatorio -size");
    } else {
        auto n = aNumero(obtener(c, "size"));
        if (!n.has_value()) r.errores.push_back("-size debe ser un numero");
        else if (*n <= 0) r.errores.push_back("-size debe ser positivo y mayor que cero");
    }

    if (tieneParam(c, "unit") && !valorPermitido(obtener(c, "unit"), {"B", "K", "M"})) {
        r.errores.push_back("-unit debe ser B, K o M");
    }

    if (!tieneParam(c, "path")) {
        r.errores.push_back("Falta el parametro obligatorio -path");
    }

    if (tieneParam(c, "type") && !valorPermitido(obtener(c, "type"), {"P", "E", "L"})) {
        r.errores.push_back("-type debe ser P, E o L");
    }

    if (tieneParam(c, "fit") && !valorPermitido(obtener(c, "fit"), {"BF", "FF", "WF"})) {
        r.errores.push_back("-fit debe ser BF, FF o WF");
    }

    if (!tieneParam(c, "name")) {
        r.errores.push_back("Falta el parametro obligatorio -name");
    }
}
