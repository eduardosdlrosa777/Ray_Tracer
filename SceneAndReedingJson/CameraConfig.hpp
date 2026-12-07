#pragma once
#include "../Vector_Rays/Vector.h"

namespace scn {
    class CameraConfig {
    private:
        Vector posicion;
        Vector mira_a;
        double fov;

    public:
        CameraConfig(const Vector& posicion, const Vector& mira_a, double fov);

        void setPosicion(const Vector& posicion);
        void setMira_a(const Vector& mira_a);
        void setFov(double fov);

        const Vector& getPosicion() const;
        const Vector& getMira_a() const;
        double getFov() const;
    };
}