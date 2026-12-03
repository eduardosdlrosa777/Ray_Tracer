#include "SceneLoader.hpp"
//Archivos fuentes y cabeceras que crean objetos que integran a Scene
#include "ImageConfig.hpp"
#include "CameraConfig.hpp"
#include "Color.h"
#include "Luz.h"
#include "Hittable.h"
#include "Vector.h"
#include "Plane.h"
#include "Sphere.h"
//cabecera para leer e interpretar el JSON
#include "json.hpp"

#include <vector>            //biblioteca para cabecera
#include <fstream>           //biblioteca para leer y escribir archivos
#include <memory>            // Para crear y administrar los unique_ptr
#include <stdexcept>         // Para lanzar errores en la ejecucion

//Crea un alias para no escribir siempre nlohmann::json en todo
using json = nlohmann::json;

namespace scn {
    /**
    *   @brief Obtiene el vector del archivo JSON
    *   @param j Objeto JSON que tiene la descripcion del vector 
    *   @return Un objeto de la clase Vector de la forma "[x,y,z]"
    *   @throws std::runtime_error si el JSON no contiene el formato indicado
    */
    Vector leerVector(const json& j){
        if(j.is_array()|| j.size() =! 3){
            throw std::runtime_error("se espera un arreglo:  [x,y,z]");
        }
        return Vector(j[0].get<double>(),j[1].get<double>(),j[2].get<double>());
    }
    /**
    *   @brief Construye una escena apartir de un archivo .json
    *   iniciando con los datos que contiene
    *   el json debe de tener el formato:
    * {
    *   "imagen": { "ancho": 400, "alto": 225 },
    *   "camara": { "posicion": [0, 1, 3], "mira_a": [0, 0, -3], "fov": 60 },
    *   "fondo": [0.6, 0.8, 1.0],
    *   "luz_ambiental": 0.1,
    *   "luces": [
    *     { "posicion": [5, 5, 0], "intensidad": 1.0 }
    *   ],
    *   "objetos": [
    *     { "tipo": "esfera", "centro": [0, 0, -3], "radio": 1,
    *       "color": [0.9, 0.3, 0.2] },
    *     { "tipo": "plano", "punto": [0, -1, 0], "normal": [0, 1, 0],
    *       "color": [0.8, 0.8, 0.8] }
    *   ]
    * }
    *   @param ruta String con la ruta del archivo a leer
    *   @throws std::runtime_error si el archivo no se pudo abrir y
    *   std::invalid_argument si el tipo de objetos no son los indicados
    *   @return La escena a partir del .json dado como parametro
    */
    Scene SceneLoader::cargarEscena(const std::string& ruta){
        std::ifstream archivo(ruta);
        if (!archivo.is_open()) {
            throw std::runtime_error("No se pudo abrir el archivo" + ruta);
        }
        json datos;
        try{
            datos = json::parse(archivo);
        } catch  (const json::parse_error& e){
            std::cerr<<"Error "<< e.what()<<"en el JSON"<<"\n"
            return 1;
        }
        //Creacion de la imagen
        int ancho = datos["imagen"]["ancho"];
        int alto = datos["imagen"]["alto"];
        ImageConfig img(ancho,alto);

        //Creacion  camara
        Vector posicion = leerVector(datos["camara"]["posicion"]);
        Vector mira_a = leerVector(datos["camara"]["mira_a"]);
        int fov = datos["camara"]["fov"];
        CameraConfig camara(posicion,mira_a,fov);

        //Creacion de fondo
        Color fondo = leerVector(datos["fondo"]);

        //Luz ambiental
        double luz_ambiental = datos["luz_ambiental"];

        //creacion de luces y agregar
        for (const auto& luz : datos["luces"]){
            double intensidad = luz["intensidad"];
            Vector position = leerVector(luz["posicion"]);
            this -> agregarLuz(Luz {position,intensidad});
        }
        //creacion de los objetos y agregar
        for(const auto& object:datos["objetos"]){
            if(object["tipo"]=="plano") {
                std::unique_ptr<Plane> plano = std::make_unique<Plane> (leerVector(object["punto"]),
                leerVector(object["normal"]),
                leerVector(object["color"]));
                this -> agregarFigura(std::move(plano));
            } else if (object["tipo"]=="esfera"){
                std::unique_ptr<Sphere> esfera = std::make_unique<Sphere> (leerVector(object["centro"]),
                object["radio"].get<double>(),
                leerVector(object["color"]));
                this -> agregarFigura(std::move(esfera));
            } else {
                throw std::invalid_argument("Tipo de figura desconocido");
            }
        }
    }

}