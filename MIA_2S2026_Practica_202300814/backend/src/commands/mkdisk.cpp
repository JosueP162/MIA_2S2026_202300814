#include "commands/mkdisk.hpp"
#include "validador_utils.hpp"

// NOTA: Segun lo confirmado por el auxiliar en el foro (11/08/2026), esta
// practica SOLO valida lexica y sintacticamente los comandos. No se simula
// si el disco "existe" ni se guarda ningun estado entre comandos -- eso
// corresponde a la funcionalidad real, que se implementara en el Proyecto No.1.

void validarMkdisk(const Command& c, ResultadoValidacion& r) {
    if (!tieneParam(c, "size")) {
        r.errores.push_back("Falta el parametro obligatorio -size");
    } else {
        auto n = aNumero(obtener(c, "size"));
        if (!n.has_value()) r.errores.push_back("-size debe ser un numero");
        else if (*n <= 0) r.errores.push_back("-size debe ser positivo y mayor que cero");
    }

    if (tieneParam(c, "fit") && !valorPermitido(obtener(c, "fit"), {"BF", "FF", "WF"})) {
        r.errores.push_back("-fit debe ser BF, FF o WF");
    }

    if (tieneParam(c, "unit") && !valorPermitido(obtener(c, "unit"), {"K", "M"})) {
        r.errores.push_back("-unit debe ser K o M");
    }

    if (!tieneParam(c, "path")) {
        r.errores.push_back("Falta el parametro obligatorio -path");
    }
}
