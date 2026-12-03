#pragma once
#include "scene.hpp"
#include <string>

namespace scn {
    /**
     * @brief Se encarga de cargar una escena a partir de un archivo JSON.
     * Lee los datos del archivo y construye un objeto Scene
     * con la configuracion y los elementos definidos en el.
     */
    class SceneLoader{

        public:
        /**
         * @brief Constructor por defecto de SceneLoader.
         */
        SceneLoader() = default;

        /**
         * @brief Carga una escena a partir de un archivo JSON.
         *
         * @param ruta Ruta del archivo JSON que contiene los datos de la escena.
         * @return Objeto Scene construido a partir de los datos del archivo.
         */
        Scene cargarEscena(const std::string& ruta);

    };
}