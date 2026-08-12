#include "commands/mount.hpp"
#include "validador_utils.hpp"

// Solo validacion lexica/sintactica de MOUNT.
// (Verificar que el disco/particion realmente existan es funcionalidad -> Proyecto No.1)

void validarMount(const Command& c, ResultadoValidacion& r) {
    if (!tieneParam(c, "path")) r.errores.push_back("Falta el parametro obligatorio -path");
    if (!tieneParam(c, "name")) r.errores.push_back("Falta el parametro obligatorio -name");
}
