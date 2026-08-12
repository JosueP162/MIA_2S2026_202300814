#pragma once
#include <string>
#include <vector>
#include <map>
#include <set>

// IMPORTANTE: Todo esto vive únicamente en memoria RAM mientras el servidor
// está corriendo. No se crea, lee ni modifica ningún archivo físico,
// tal como exige el enunciado ("sin ejecutar ninguna acción real sobre
// archivos o particiones"). Es solo para poder validar relaciones entre
// comandos, ej: "MOUNT antes de MKFS", "el usuario ya existe", etc.

struct ParticionSim {
    std::string nombre;
    std::string tipo;      // P, E, L
    long size = 0;
};

struct DiscoSim {
    std::string path;
    std::vector<ParticionSim> particiones;
};

struct MontajeSim {
    std::string id;
    std::string diskPath;
    std::string nombreParticion;
};

class Estado {
public:
    static Estado& instancia() {
        static Estado e;
        return e;
    }

    std::map<std::string, DiscoSim> discos;         // clave: path
    std::map<std::string, MontajeSim> montajes;      // clave: id generado
    std::set<std::string> usuarios;                  // nombres de usuario

    // Genera un id simple tipo "241A": 2 dígitos del carnet + correlativo + letra de disco.
    // AJUSTA "CARNET" a tu propio número de carnet, y confirma el formato exacto
    // con tu auxiliar (algunos piden otra convención).
    std::string generarIdMontaje(const std::string& diskPath) {
        const std::string carnetSufijo = "24"; // <-- cambia esto por los últimos 2 dígitos de tu carnet

        // ¿Ya existe una letra asignada a este disco?
        if (letraPorDisco.find(diskPath) == letraPorDisco.end()) {
            char letra = 'A' + static_cast<char>(letraPorDisco.size());
            letraPorDisco[diskPath] = letra;
        }
        correlativo++;
        return carnetSufijo + std::to_string(correlativo) + std::string(1, letraPorDisco[diskPath]);
    }

private:
    Estado() = default;
    int correlativo = 0;
    std::map<std::string, char> letraPorDisco;
};
