#pragma once
#include "Scene.hpp"
#include <string>

namespace scn {
    class SceneLoader {
    public:
        SceneLoader() = default;
        Scene cargarEscena(const std::string& ruta);
    };
}