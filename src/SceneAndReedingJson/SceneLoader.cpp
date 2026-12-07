#include "SceneLoader.hpp"
#include "ImageConfig.hpp"
#include "CameraConfig.hpp"
#include "../lighting/Color.h"
#include "../lighting/Luz.h"
#include "../geometry/Hittable.h"
#include "../Vector_Rays/Vector.h"
#include "../geometry/Plane.h"
#include "../geometry/Sphere.h"
#include "json.hpp"

#include <fstream>
#include <memory>
#include <stdexcept>
#include <vector>

using json = nlohmann::json;

namespace scn {

    Vector leerVector(const json& j) {
        if (!j.is_array() || j.size() != 3) {
            throw std::runtime_error("Se espera un arreglo de 3 elementos: [x, y, z]");
        }
        return Vector(j[0].get<double>(), j[1].get<double>(), j[2].get<double>());
    }

    Scene SceneLoader::cargarEscena(const std::string& ruta) {
        std::ifstream archivo(ruta);
        if (!archivo.is_open()) {
            throw std::runtime_error("No se pudo abrir el archivo: " + ruta);
        }

        json datos;
        try {
            datos = json::parse(archivo);
        } catch (const json::parse_error& e) {
            throw std::runtime_error(std::string("Error de sintaxis en el JSON: ") + e.what());
        }

        // Creacion de la imagen
        int ancho = datos["imagen"]["ancho"].get<int>();
        int alto  = datos["imagen"]["alto"].get<int>();
        ImageConfig img(ancho, alto);

        // Creacion de la camara
        Vector posicion = leerVector(datos["camara"]["posicion"]);
        Vector mira_a   = leerVector(datos["camara"]["mira_a"]);
        double fov      = datos["camara"]["fov"].get<double>();
        CameraConfig camara(posicion, mira_a, fov);

        // Creacion de fondo y luz ambiental
        Color fondo = leerVector(datos["fondo"]);
        double luz_ambiental = datos["luz_ambiental"].get<double>();

        // Construimos la escena base
        Scene escena(img, camara, fondo, luz_ambiental);

        // Creacion de luces
        for (const auto& luz : datos["luces"]) {
            double intensidad = luz["intensidad"].get<double>();
            Vector position   = leerVector(luz["posicion"]);
            escena.agregarLuz(Luz{position, intensidad});
        }

        // Creacion de los objetos
        for (const auto& object : datos["objetos"]) {
            std::string tipo = object["tipo"].get<std::string>();

            if (tipo == "plano") {
                auto plano = std::make_unique<Plane>(
                    leerVector(object["punto"]),
                    leerVector(object["normal"]),
                    leerVector(object["color"])
                );
                escena.agregarFigura(std::move(plano));

            } else if (tipo == "esfera") {
                auto esfera = std::make_unique<Sphere>(
                    leerVector(object["centro"]),
                    object["radio"].get<double>(),
                    leerVector(object["color"])
                );
                escena.agregarFigura(std::move(esfera));

            } else {
                throw std::invalid_argument("Tipo de figura desconocido: " + tipo);
            }
        }

        return escena;
    }

}