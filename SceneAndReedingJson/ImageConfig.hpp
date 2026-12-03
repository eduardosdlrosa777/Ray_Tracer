#pragma once

namespace scn {
    /**
    * @brief Almacena la configuracion de las dimensiones de una imagen.
    * Contiene el ancho y el alto de la imagen.
    */
    class ImageConfig{
        private:
        int ancho;
        int alto;
        public:

        /**
        * @brief Construye una configuracin de imagen.
        * @param ancho Ancho inicial de la imagen en pixeles.
        * @param alto Alto inicial de la imagen en pixeles.
        */
        ImageConfig(int ancho, int alto);

        //getters

        /**
        * @brief Obtiene el ancho de la imagen.
        * @return Ancho de la imagen en pixeles.
        */
        int getAncho() const;

        /**
        * @brief Obtiene el alto de la imagen.
        * @return Alto de la imagen en pixeles.
        */
        int getAlto() const;

        //getters

        /**
        * @brief Modifica el ancho de la imagen.
        * @param anchoNuevo Nuevo ancho de la imagen en pixeles.
        */
        void setAncho(int anchoNuevo);

        /**
        * @brief Modifica el alto de la imagen.
        * @param altoNuevo Nuevo alto de la imagen en píxeles.
        */
        void setAlto(int altoNuevo);
    };
}
