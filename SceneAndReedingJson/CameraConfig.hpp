#pragma once
#include "Vector.h"
namespace scn {
    class CameraConfig {
        private:
        Vector posicion;
        Vector mira_a;
        int fov; 
        public:
        //constructor con parametros
        CameraConfig( const Vector& posicion, const Vector& mira_a, double fov);
        //setters
        void setPosicion(const Vector& posicion);
        void setMira_a(const Vector& mira_a);
        void setFov(int fov);
        //getters
        const Vector& getPosicion() const;
        const Vector& getMira_a() const;
        int getFov() const;


           
    };
}
