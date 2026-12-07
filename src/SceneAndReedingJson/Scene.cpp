#include "Scene.hpp"
#include <utility>
namespace scn {
    /**
    * @brief Construye una escena con sus parametros iniciales.
    *
    * @param imagen Objeto de tipo ImageConfig que contiene las dimensiones de la imagen.
    * @param camara Objeto de tipo CameraConfig que contiene la configuracion de la camara.
    * @param fondo Color de fondo de la escena.
    * @param lightAmb Intensidad de la luz ambiental de la escena.
    */
    Scene::Scene( const ImageConfig& imagen, const CameraConfig& camara,const Color& fondo, double lightAmb)
    : imagen(imagen),
    camara(camara),
    fondo(fondo),
    lightAmb(lightAmb){}
    //Considerar una excepcion si la escena requiere
    // al menos una luz y una figura o aspectos con luz ambiental o fondo.

    /**
    * @brief Obtiene la configuracion de la imagen de la escena.
    * @return Referencia constante al objeto ImageConfig.
    */
    const ImageConfig& Scene::getImagen() const{
        return this->imagen;
    }
    /**
    * @brief Obtiene la configuracion de la camara de la escena.
    * @return Referencia constante al objeto CameraConfig.
    */
    const CameraConfig& Scene::getCamara() const{
        return this->camara;
    }
    /**
    * @brief Obtiene el color de fondo de la escena.
    * @return Referencia constante al color de fondo.
    */
    const Color& Scene::getFondo() const{
        return this->fondo;
    }
    /**
    * @brief Obtiene la intensidad de la luz ambiental.
    * @return Valor de la intensidad de la luz ambiental.
    */
    double Scene::getLightAmb() const{
        return this->lightAmb;
    }
    /**
    * @brief Obtiene las luces almacenadas en la escena.
    * @return Referencia constante al vector de luces.
    */
    const std::vector<Luz>& Scene::getLuces() const{
        return this->luces;
    }
    /**
    * @brief Obtiene las figuras geometricas de la escena.
    * @return Referencia constante al vector de punteros inteligentes
    * que administran las figuras geometricas.
    */
    const std::vector<std::unique_ptr<Hittable>>& Scene::getFiguras() const{
        return this->figuras;
    }
    /**
    * @brief Modifica la configuracion de la camara.
    * @param camara Nueva configuracion de la camara.
    */
    void Scene::setCamara(const CameraConfig& camara){
        this->camara = camara;
    }
    /**
    * @brief Modifica el color de fondo de la escena.
    * @param fondo Nuevo color de fondo.
    */
    void Scene::setFondo(const Color& fondo){
        this->fondo = fondo;
    }
    /**
    * @brief Modifica la intensidad de la luz ambiental.
    * @param lightAmb Nueva intensidad de la luz ambiental.
    */
    void Scene::setLightAmb(double lightAmb){
        this->lightAmb = lightAmb;
    }
    /**
    * @brief Agrega una luz a la escena.
    * @param luz Objeto de tipo Luz que se agregara a la escena.
    */
    void Scene::agregarLuz(const Luz& luz){
        luces.push_back(luz);
    }
    /**
    * @brief Agrega una figura geometrica a la escena.
    * Pasa la propiedad del objeto a la coleccion de figuras de la escena.
    *
    * @param figura Puntero inteligente que administra la figura que se agregan.
    */
    void Scene::agregarFigura(std::unique_ptr<Hittable> figura){
        figuras.push_back(std::move(figura));
    }

    //falta checar para ambos casos de figuras y luces si es posbile que en 
    //una escena existan dos luces o dos figuras iguales


}