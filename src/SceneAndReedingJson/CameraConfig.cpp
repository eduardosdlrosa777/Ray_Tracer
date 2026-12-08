#include "CameraConfig.hpp"
#include <stdexcept>

namespace scn {

    /**
     * @brief Constructor que inicializa la configuracion de la camara.
     * @param posicion Vector que representa la posicion de la camara.
     * @param mira_a Vector que representa el punto hacia el que mira la camara.
     * @param fov Campo de vision de la camara expresado en grados.
     * @throws std::invalid_argument Si el FOV no se encuentra entre 0 y 180 grados.
     */
    CameraConfig::CameraConfig(const Vector& posicion, const Vector& mira_a, double fov)
        : posicion(posicion), mira_a(mira_a), fov(fov) {
        if (fov <= 0.0 || fov >= 180.0) {
            throw std::invalid_argument("FOV invalido: debe estar entre 0 y 180 grados");
        }
    }

    /**
     * @brief Modifica la posicion de la camara.
     * @param posicion Nueva posicion de la camara.
     */
    void CameraConfig::setPosicion(const Vector& posicion) {
        this->posicion = posicion;
    }

    /**
     * @brief Modifica el punto hacia el que mira la camara.
     * @param mira_a Nuevo punto de orientacion de la camara.
     */
    void CameraConfig::setMira_a(const Vector& mira_a) {
        this->mira_a = mira_a;
    }

    /**
     * @brief Modifica el campo de vision de la camara.
     * @param nuevoFov Nuevo campo de vision expresado en grados.
     * @throws std::invalid_argument Si el FOV no se encuentra entre 0 y 180 grados.
     */
    void CameraConfig::setFov(double nuevoFov) {
        if (nuevoFov <= 0.0 || nuevoFov >= 180.0) {
            throw std::invalid_argument("FOV invalido: debe estar entre 0 y 180 grados");
        }
        fov = nuevoFov;
    }

    /**
     * @brief Obtiene la posicion actual de la camara.
     * @return Referencia constante al vector de posicion.
     */
    const Vector& CameraConfig::getPosicion() const {
        return this->posicion;
    }

    /**
     * @brief Obtiene el punto hacia el que mira la camara.
     * @return Referencia constante al vector de orientacion.
     */
    const Vector& CameraConfig::getMira_a() const {
        return this->mira_a;
    }

    /**
     * @brief Obtiene el campo de vision actual de la camara.
     * @return Campo de vision expresado en grados.
     */
    double CameraConfig::getFov() const {
        return this->fov;
    }

}