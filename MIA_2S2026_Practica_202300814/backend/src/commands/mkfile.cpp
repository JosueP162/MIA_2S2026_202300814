#include "commands/mkfile.hpp"
#include "validador_utils.hpp"

void validarMkfile(const Command& c, ResultadoValidacion& r) {
    if (!tieneParam(c, "path")) {
        r.errores.push_back("Falta el parámetro obligatorio -path");
    }

    if (tieneParam(c, "size")) {
        auto n = aNumero(obtener(c, "size"));
        if (!n.has_value()) r.errores.push_back("-size debe ser un número");
        else if (*n < 0) r.errores.push_back("-size no puede ser negativo");
    }

    // -r no requiere validación de valor (es una bandera)
    // -cont es opcional, solo debe venir con una ruta (no vacía)
    if (tieneParam(c, "cont") && obtener(c, "cont").empty()) {
        r.errores.push_back("-cont no puede estar vacío si se especifica");
    }
}
