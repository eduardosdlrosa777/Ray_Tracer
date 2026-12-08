#pragma once

/**
 * @file CameraConfig.hpp
 * @brief Clase  encargada de almacenar y
 * gestionar la configuración de la cámara de la escena.
 */

#include "../Vector_Rays/Vector.h"

namespace scn {

    /**
     * @class CameraConfig
     * @brief Representa la configuración de una cámara dentro de la escena.
     *
     * Almacena la posición de la cámara, el punto hacia el que está orientada
     * y su campo de visión (FOV).
     */
    class CameraConfig {
    private:
        Vector posicion; 
        Vector mira_a;  
        double fov;      

    public:

        /**
         * @brief Constructor de la configuración de la cámara.
         * @param posicion Vector que representa la posición de la cámara.
         * @param mira_a Vector que representa el punto hacia el que mira la cámara.
         * @param fov Campo de visión de la cámara, expresado en grados.
         */
        CameraConfig(const Vector& posicion, const Vector& mira_a, double fov);

        /**
         * @brief Modifica la posición de la cámara.
         * @param posicion Nueva posición de la cámara.
         */
        void setPosicion(const Vector& posicion);

        /**
         * @brief Modifica el punto hacia el que mira la cámara.
         * @param mira_a Nuevo punto de orientación de la cámara.
         */
        void setMira_a(const Vector& mira_a);

        /**
         * @brief Modifica el campo de visión de la cámara.
         * @param fov Nuevo campo de visión, expresado en grados.
         */
        void setFov(double fov);

        /**
         * @brief Obtiene la posición actual de la cámara.
         * @return Referencia constante al vector de posición.
         */
        const Vector& getPosicion() const;

        /**
         * @brief Obtiene el punto hacia el que mira la cámara.
         * @return Referencia constante al vector de orientación.
         */
        const Vector& getMira_a() const;

        /**
         * @brief Obtiene el campo de visión de la cámara.
         * @return Valor del campo de visión en grados.
         */
        double getFov() const;
    };
}