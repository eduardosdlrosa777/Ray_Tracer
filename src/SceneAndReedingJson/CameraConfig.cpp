#include "CameraConfig.hpp"
#include <stdexcept>

namespace scn {

    CameraConfig::CameraConfig(const Vector& posicion, const Vector& mira_a, double fov)
        : posicion(posicion), mira_a(mira_a), fov(fov) {
        if (fov <= 0.0 || fov >= 180.0) {
            throw std::invalid_argument("FOV invalido: debe estar entre 0 y 180 grados");
        }
    }

    void CameraConfig::setPosicion(const Vector& posicion) {
        this->posicion = posicion;
    }

    void CameraConfig::setMira_a(const Vector& mira_a) {
        this->mira_a = mira_a;
    }

    void CameraConfig::setFov(double nuevoFov) {
        if (nuevoFov <= 0.0 || nuevoFov >= 180.0) {
            throw std::invalid_argument("FOV invalido: debe estar entre 0 y 180 grados");
        }
        fov = nuevoFov;
    }

    const Vector& CameraConfig::getPosicion() const {
        return this->posicion;
    }

    const Vector& CameraConfig::getMira_a() const {
        return this->mira_a;
    }

    double CameraConfig::getFov() const {
        return this->fov;
    }

}