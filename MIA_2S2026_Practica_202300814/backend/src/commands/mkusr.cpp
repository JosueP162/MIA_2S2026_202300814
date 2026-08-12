#include "commands/mkusr.hpp"
#include "validador_utils.hpp"

// Solo validacion lexica/sintactica de MKUSR.
// (Verificar si el usuario ya existe es funcionalidad -> Proyecto No.1)

void validarMkusr(const Command& c, ResultadoValidacion& r) {
    if (!tieneParam(c, "user")) r.errores.push_back("Falta el parametro obligatorio -user");
    else if (obtener(c, "user").size() > 10) r.errores.push_back("-user no puede tener mas de 10 caracteres");

    if (!tieneParam(c, "pass")) r.errores.push_back("Falta el parametro obligatorio -pass");
    else if (obtener(c, "pass").size() > 10) r.errores.push_back("-pass no puede tener mas de 10 caracteres");

    if (!tieneParam(c, "grp")) r.errores.push_back("Falta el parametro obligatorio -grp");
    else if (obtener(c, "grp").size() > 10) r.errores.push_back("-grp no puede tener mas de 10 caracteres");
}
