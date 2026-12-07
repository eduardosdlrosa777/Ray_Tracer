#include "ImageConfig.hpp"
#include <stdexcept>
namespace scn{
    /**
        * @brief Construye una configuracin de imagen.
        * @param ancho Ancho inicial de la imagen en pixeles.
        * @param alto Alto inicial de la imagen en pixeles.
        * @throws std::invalid_argument si las dimensiones no son positivas 
        */
    ImageConfig::ImageConfig(int ancho, int alto)
    : ancho(ancho), alto(alto) {
        if (ancho <= 0 || alto <= 0) {
            throw std::invalid_argument("Las dimensiones deben ser positivas");
        }
    }

    /**
    * @brief Obtiene el ancho de la imagen.
    * @return Ancho de la imagen en pixeles.
    */
    int ImageConfig::getAncho() const{
        return this->ancho;
    }

    /**
    * @brief Obtiene el alto de la imagen.
    * @return Alto de la imagen en pixeles.
    */
    int ImageConfig::getAlto() const{
        return this->alto;
    }

    /**
    * @brief Modifica el ancho de la imagen.
    * @param anchoNuevo Nuevo ancho de la imagen en pixeles.
    * @throws std::invalid_argument si el nuevo ancho es negativo.
    */
    void ImageConfig::setAncho(int anchoNuevo){
        if (anchoNuevo <= 0) {
            throw std::invalid_argument("El ancho debe ser positivo");
        }
        ancho = anchoNuevo;
    }

    /**
    * @brief Modifica el alto de la imagen.
    * @param altoNuevo Nuevo alto de la imagen en pixeles.
    * @throws std::invalid_argument si el nuevo alto es negativo.
    */
    void ImageConfig::setAlto(int altoNuevo){
        if (altoNuevo <= 0) {
            throw std::invalid_argument("El alto debe ser positivo");
        }
        alto = altoNuevo;
    }

}