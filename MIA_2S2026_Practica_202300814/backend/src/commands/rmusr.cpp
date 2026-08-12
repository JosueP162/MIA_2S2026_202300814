#include "commands/rmusr.hpp"
#include "validador_utils.hpp"

// Solo validacion lexica/sintactica de RMUSR.
// (Verificar si el usuario existe realmente es funcionalidad -> Proyecto No.1)

void validarRmusr(const Command& c, ResultadoValidacion& r) {
    if (!tieneParam(c, "user")) {
        r.errores.push_back("Falta el parametro obligatorio -user");
    }
}
