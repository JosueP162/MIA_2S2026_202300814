#include "commands/rmdisk.hpp"
#include "validador_utils.hpp"

// Solo validacion lexica/sintactica: -path obligatorio.
// (La verificacion de si el disco realmente existe es funcionalidad -> Proyecto No.1)

void validarRmdisk(const Command& c, ResultadoValidacion& r) {
    if (!tieneParam(c, "path")) {
        r.errores.push_back("Falta el parametro obligatorio -path");
    }
}
