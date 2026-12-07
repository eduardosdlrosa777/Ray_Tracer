#include <chrono>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "src/SceneAndReedingJson/Scene.hpp"
#include "src/SceneAndReedingJson/SceneLoader.hpp"
#include "src/Camera/Renderer.h"
#include "src/Camera/ImageWriter.h"

int main(int argc, char* argv[]) {
    std::string rutaEscena = "escena.json";
    std::string rutaSalida = "render.ppm";
    int trabajadores = 0; // 0 = automatico si no se especifica --trabajadores

    try {
        std::vector<std::string> posicionales;

        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--trabajadores") {
                if (i + 1 >= argc) {
                    throw std::invalid_argument("Falta el numero despues de --trabajadores.");
                }
                int n = std::stoi(argv[++i]);
                if (n < 1) {
                    throw std::invalid_argument("El numero de trabajadores debe ser al menos 1.");
                }
                trabajadores = n;
            } else {
                posicionales.push_back(arg);
            }
        }

        if (posicionales.size() >= 1) rutaEscena = posicionales[0];
        if (posicionales.size() >= 2) rutaSalida = posicionales[1];
        if (posicionales.size() > 2) {
            throw std::invalid_argument("Uso: raytracer.exe <escena.json> <salida.ppm> [--trabajadores N]");
        }

        auto inicioTotal = std::chrono::high_resolution_clock::now();

        std::cout << "Cargando escena desde: " << rutaEscena << "...\n";
        scn::SceneLoader cargador;
        scn::Scene escena = cargador.cargarEscena(rutaEscena);

        const int ancho = escena.getImagen().getAncho();
        const int alto  = escena.getImagen().getAlto();
        std::cout << "Resolucion: " << ancho << "x" << alto << " px | Trabajadores: "
                  << (trabajadores > 0 ? std::to_string(trabajadores) : "auto") << "\n";

        std::cout << "Renderizando...\n";
        auto inicioRender = std::chrono::high_resolution_clock::now();

        Renderer renderer(escena);
        std::vector<Color> pixeles = renderer.renderizar(trabajadores);

        auto finRender = std::chrono::high_resolution_clock::now();

        std::cout << "Guardando imagen en: " << rutaSalida << "...\n";
        ImageWriter::guardarPPM(rutaSalida, pixeles, ancho, alto);

        auto finTotal = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double> tiempoRender = finRender - inicioRender;
        std::chrono::duration<double> tiempoTotal  = finTotal - inicioTotal;

        std::cout << "Listo.\n";
        std::cout << "Tiempo de renderizado: " << tiempoRender.count() << " s\n";
        std::cout << "Tiempo total:         " << tiempoTotal.count() << " s\n";
        return 0;

    } catch (const std::invalid_argument& e) {
        std::cerr << "Error de argumentos o escena: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}