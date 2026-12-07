#pragma once
#include <vector>
#include <memory>
#include "ImageConfig.hpp"
#include "CameraConfig.hpp"
#include "../lighting/Color.h"
#include "../lighting/Luz.h"
#include "../geometry/Hittable.h"



namespace scn {
    /**
     * @brief Representa una escena del Ray Tracer.
     * Almacena la configuracion de la imagen, la camara, el color de fondo,
     * la iluminacion ambiental, las luces y las figuras geometricas.
    */
    class Scene {
        private:

        ImageConfig imagen;
        CameraConfig camara;
        Color fondo; 
        double lightAmb;
        std::vector<Luz> luces;
        std::vector<std::unique_ptr<Hittable>> figuras;
        public:

        //constructor

        /**
         * @brief Construye una escena con sus parametros iniciales.
         *
         * @param imagen Configuracion de las dimensiones de la imagen.             * @param camara Configuracion de la camara de la escena.
         * @param fondo Color de fondo de la escena.
         * @param lightAmb Intensidad de la luz ambiental.
        */
        Scene( const ImageConfig& imagen, const CameraConfig& camara, 
        const Color& fondo,
        double lightAmb);
        //~Scene() = default;

        //getters

        /**
         * @brief Obtiene la configuracion de la imagen.
         * @return Referencia constante al objeto ImageConfig.
        */
        const ImageConfig& getImagen() const;

        /**
         * @brief Obtiene la configuracion de la camara.
         * @return Referencia constante al objeto CameraConfig.
        */
        const CameraConfig& getCamara() const;

        /**
         * @brief Obtiene el color de fondo de la escena.
         * @return Referencia constante al color de fondo.
        */
        const Color& getFondo() const;

        /**
         * @brief Obtiene la intensidad de la luz ambiental.
         * @return Intensidad de la luz ambiental.
        */
        double getLightAmb() const;

        /**
         * @brief Obtiene las luces almacenadas en la escena.
         * @return Referencia constante al vector de luces.
        */
        const std::vector<Luz>& getLuces() const;

        /**
         * @brief Obtiene las figuras geomatricas de la escena.
         * @return Referencia constante al vector de punteros inteligentes             * que administran las figuras.
        */
        const std::vector<std::unique_ptr<Hittable>>& getFiguras() const;

        // Setters

        /**
         * @brief Modifica la configuracion de la camara.
         * @param camara Nueva configuracion de la camara.
        */
        void setCamara(const CameraConfig& camara);

        /**
         * @brief Modifica el color de fondo de la escena.
         * @param fondo Nuevo color de fondo.
        */
        void setFondo(const Color& fondo);

        /**
         * @brief Modifica la intensidad de la luz ambiental.
         * @param lightAmb Nueva intensidad de la luz ambiental.
        */
        void setLightAmb(double lightAmb);

        // Metodos

        /**
         * @brief Agrega una luz a la escena.
         * @param luz Objeto de tipo Luz que se agregara.
        */
        void agregarLuz(const Luz& luz);

        /**
         * @brief Agrega una figura geometrica a la escena.
         * Transfiere la propiedad de la figura a la coleccion de figuras
         * administrada por la escena.
         * @param figura Puntero inteligente que administra la figura
         * que se agregara.
        */
        void agregarFigura(std::unique_ptr<Hittable> figura);
    };

}
