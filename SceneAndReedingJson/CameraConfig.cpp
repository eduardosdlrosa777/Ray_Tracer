#include "CameraConfig.hpp"
#include <stdexcept>
namespace scn{
    /**
     * @brief Construye una configuracion de camara con sus parametros iniciales.
     *
     * @param posicion Vector que representa la posicion de la camara.
     * @param mira_a Vector que representa el punto hacia el que apunta la camara.
     * @param fov Angulo de vision de la camara.
     */
    CameraConfig::CameraConfig(const Vector& posicion, const Vector& mira_a, int fov)
    : posicion(posicion),
      mira_a(mira_a),
    fov(fov) {}

    //implementacion de setters

    /**
     * @brief Modifica la posicon de la camara.
     * @param posicion Nuevo vector de posicion de la camara.
     */
    void CameraConfig::setPosicion(const Vector& posicion){
        this->posicion = posicion;
    }

    /**
     * @brief Modifica el punto hacia el que mira la camara.
     * @param mira_a Nuevo vector que representa el punto al que se mira.
     */
    void CameraConfig::setMira_a(const Vector& mira_a){
        this->mira_a = mira_a;
    }


    // igual que fov, ver si es valido que sea un vector 0 la relacion
    // entre la posicion de la camara y a donde mira


    /**
     * @brief Modifica el angulo de vision de la camara.
     * @param nuevoFov Nuevo angulo de vision expresado en grados.
     */
    void CameraConfig::setFov(int nuevoFov){
    //    if(nuevoFov <= 0 || nuevoFov >= 180) {
    //        throw std::invalid_argument("FOV invalido");
    //   }
    // falta saber el rango de restriccion del fov 

       fov= nuevoFov;
    }

    //implementacion de getters

    /**
     * @brief Obtiene la posicion de la camara.
     * @return Referencia constante al vector de posicion.
     */
    const Vec3& CameraConfig::getPosicion() const {
        return this->posicion;
    }

    /**
     * @brief Obtiene el punto hacia el que apunta la camara.
     * @return Referencia constante al vector de destino.
     */
    const Vec3& CameraConfig::getMira_a() const{
        return this->mira_a;
    }

    /**
     * @brief Obtiene el angulo de vision de la camara.
     * @return Angulo de vision expresado en grados.
     */
    int CameraConfig::getFov() const{
        return this->fov;
    }

}