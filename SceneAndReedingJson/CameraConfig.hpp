#pragma once
#include "Vector.h"
namespace scn {
    /**
     * @brief Almacena la configuracion de la camara de una escena.
     * Contiene la posicion de la camara, el punto hacia el que mira
     * y su angulo de vision (fov).
     */
    class CameraConfig {
        private:
        Vector posicion;
        Vector mira_a;
        int fov; 
        public:

        /**
         * @brief Construye una configuracion de camara.
         * @param posicion Vector que representa la posicion de la camara.
         * @param mira_a Vector que representa el punto hacia el que apunta la camara.
         * @param fov Angulo de vision de la camara.
         */
        CameraConfig( const Vector& posicion, const Vector& mira_a, double fov);
        
        //setters

        /**
        * @brief Modifica la posicon de la camara.
        * @param posicion Nuevo vector de posicion de la camara.
        */
        void setPosicion(const Vector& posicion);

        /**
        * @brief Modifica el punto hacia el que mira la camara.
        * @param mira_a Nuevo vector que representa el punto al que se mira.
        */
        void setMira_a(const Vector& mira_a);

        /**
        * @brief Modifica el angulo de vision de la camara.
        * @param nuevoFov Nuevo angulo de vision expresado en grados.
        */
        void setFov(int fov);

        //getters

        /**
        * @brief Obtiene la posicion de la camara.
        * @return Referencia constante al vector de posicion.
        */
        const Vector& getPosicion() const;

        /**
        * @brief Obtiene el punto hacia el que apunta la camara.
        * @return Referencia constante al vector de destino.
        */
        const Vector& getMira_a() const;

        /**
        * @brief Obtiene el angulo de vision de la camara.
        * @return Angulo de vision expresado en grados.
        */
        int getFov() const;


           
    };
}
