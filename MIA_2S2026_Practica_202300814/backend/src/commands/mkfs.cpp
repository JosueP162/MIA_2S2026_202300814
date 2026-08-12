#include "commands/mkfs.hpp"
#include "validador_utils.hpp"

// Solo validacion lexica/sintactica de MKFS.
// (Verificar que el id realmente corresponda a un montaje previo es
// funcionalidad -> Proyecto No.1)

void validarMkfs(const Command& c, ResultadoValidacion& r) {
    if (!tieneParam(c, "id")) {
        r.errores.push_back("Falta el parametro obligatorio -id");
    }
    if (tieneParam(c, "type") && !valorPermitido(obtener(c, "type"), {"FULL"})) {
        r.errores.push_back("-type solo admite el valor Full");
    }
}
